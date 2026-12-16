"""Independent native nine-way construction with external MSVC sort oracle.

No repository C builder/sorter or installed client code is executed. The
Microsoft source templates use their original license; see LICENSES/.
"""
import argparse
import hashlib
import struct
from pathlib import Path
import subprocess
import tempfile
import numpy as np
from bedrock_climate_sort_export import EXPECTED, function, records, key, literal, signed


def oracle_source(source):
    names=['_Push_heap_by_index','_Pop_heap_hole_by_index','_Pop_heap_hole_unchecked',
           '_Pop_heap_unchecked','_Make_heap_unchecked','_Sort_heap_unchecked',
           '_Insertion_sort_unchecked','_Med3_unchecked','_Guess_median_unchecked',
           '_Partition_by_median_guess_unchecked','_Sort_unchecked']
    return r'''
// Copyright (c) Microsoft Corporation. Apache-2.0 WITH LLVM-exception.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <vector>
#define _CONSTEXPR20
#define _STD ref::
#define _DEBUG_LT_PRED(P,A,B) (P)(A,B)
#define _STL_INTERNAL_CHECK(X) assert(X)
namespace ref {
using namespace std;
template<class I> using _Iter_diff_t=typename iterator_traits<I>::difference_type;
template<class I> using _Iter_value_t=typename iterator_traits<I>::value_type;
template<class I> I _Prev_iter(I x) { return --x; }
template<class I> I _Next_iter(I x) { return ++x; }
template<class I> I _Move_backward_unchecked(I a,I b,I d) { return std::move_backward(a,b,d); }
constexpr int _ISORT_MAX=32;
'''+'\n'.join(function(source,n) for n in names)+r'''
}
int main() {
 int n;
 while(std::cin>>n && n>=0) {
   std::vector<std::array<int64_t,7>> keys(n);
   for(auto& row:keys) for(auto& x:row) std::cin>>x;
   std::vector<int> order(n); for(int i=0;i<n;i++) order[i]=i;
   if(n) ref::_Sort_unchecked(order.data(),order.data()+n,ptrdiff_t(n),
       [&](int a,int b){return keys[a]<keys[b];});
   for(int i=0;i<n;i++) std::cout<<(i?" ":"")<<order[i];
   std::cout<<std::endl;
 }
}
'''


class Oracle:
    def __init__(self,exe):
        self.process=subprocess.Popen([str(exe)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True)

    def sort(self,items,axis,mode):
        p=self.process
        raw=[str(len(items))]
        for item in items:
            raw.extend(map(str,key(item['box'],axis,mode)))
        p.stdin.write(' '.join(raw)+'\n')
        p.stdin.flush()
        reply=p.stdout.readline()
        if not reply:
            raise RuntimeError('Sort oracle terminated')
        order=list(map(int,reply.split()))
        if sorted(order)!=list(range(len(items))):
            raise ValueError('Invalid oracle permutation')
        return [items[i] for i in order]

    def close(self):
        self.process.stdin.write('-1\n')
        self.process.stdin.flush()
        self.process.stdin.close()
        if self.process.wait(timeout=10):
            raise RuntimeError('Sort oracle failed')


def aggregate(items):
    return [(min(x['box'][d][0] for x in items),max(x['box'][d][1] for x in items)) for d in range(7)]


def build(items,oracle):
    if len(items)==1:
        return items[0]
    if len(items)<=9:
        return {'box':aggregate(items),'children':oracle.sort(items,0,2)}
    f=np.float32
    exponent=np.floor(f(f(np.log(f(f(len(items))-f(.01))))*f(.45511960983276367)))
    bucket_size=int(9.0**float(exponent))
    if not 0<bucket_size<len(items):
        raise ValueError('Native float bucket sizing did not reduce list')
    best=None
    for axis in range(7):
        # The input list is sorted again for every candidate axis.
        items=oracle.sort(items,axis,0)
        buckets=[]
        for start in range(0,len(items),bucket_size):
            members=items[start:start+bucket_size]
            buckets.append({'box':aggregate(members),'members':members})
        cost=signed(sum(signed(abs(signed(hi-lo))) for bucket in buckets for lo,hi in bucket['box']))
        if best is None or cost<best[0]:
            best=(cost,axis,buckets)
    _,axis,buckets=best
    buckets=oracle.sort(buckets,axis,1)
    children=[build(bucket['members'],oracle) for bucket in buckets]
    return {'box':aggregate(items),'children':children}


def flatten(root):
    queue=[root]
    result=[]
    for item in queue:
        children=item.get('children',[])
        start=len(queue) if children else 0
        result.append((item['box'],start,len(children),not bool(children),item.get('source',0xffffffff)))
        queue.extend(children)
    return result


def node(box,start=0,count=0,leaf=True):
    return '{{'+','.join('{'+literal(a)+','+literal(b)+'}' for a,b in box)+'},'+f'{start},{count},{int(leaf)}'+'}'


def tree_hash(tree):
    value=14695981039346656037
    for box,start,count,leaf,source in tree:
        data=struct.pack('<14qIIBI',*(v for pair in box for v in pair),
                         start,count,int(leaf),source)
        for byte in data:
            value=((value^byte)*1099511628211)&((1<<64)-1)
    return value


def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--algorithm',required=True,type=Path)
    parser.add_argument('--compiler',default='C:/msys64/mingw64/bin/g++.exe')
    args=parser.parse_args()
    data=args.algorithm.read_bytes().replace(b'\r\n',b'\n')
    if hashlib.sha256(data).hexdigest()!=EXPECTED:
        raise ValueError('Unrecognized versioned MSVC source')
    leaves,trees,cases,hashes=[],[],[],[]
    with tempfile.TemporaryDirectory(prefix='cubiomes-native-tree-') as temp:
        cpp,exe=Path(temp)/'oracle.cpp',Path(temp)/'oracle.exe'
        cpp.write_text(oracle_source(data.decode()),encoding='ascii')
        subprocess.run([args.compiler,'-std=c++17','-O2',str(cpp),'-o',str(exe)],check=True)
        oracle=Oracle(exe)
        try:
            for count,reverse in [(n,False) for n in [1,2,9,10,32,33,81,82,129,243,729,730]]+[(n,True) for n in [9,33,82,129]]:
                pool=records()[:125]
                boxes=[pool[(i*37)%125] for i in range(count)]
                if reverse:
                    boxes.reverse()
                items=[{'box':box,'source':i} for i,box in enumerate(boxes)]
                tree=flatten(build(items,oracle))
                cases.append((len(leaves),count,len(trees),len(tree)))
                leaves.extend(boxes)
                trees.extend(tree)
            for count in [6561,6562,8192]:
                pool=records()[:125]
                items=[{'box':pool[(i*37)%125],'source':i} for i in range(count)]
                tree=flatten(build(items,oracle))
                hashes.append((count,len(tree),tree_hash(tree)))
        finally:
            oracle.close()
    print('/* Independent native construction / versioned MSVC sorting, synthetic leaves. */')
    print('static const BedrockClimateTreeNode builderLeaves[] = {')
    for box in leaves: print(node(box)+',')
    print('};\nstatic const BedrockClimateTreeNode builtNodes[] = {')
    for box,start,count,leaf,_ in trees: print(node(box,start,count,leaf)+',')
    print('};\nstatic const uint32_t builtSources[] = {')
    print(','.join('UINT32_MAX' if row[4]==0xffffffff else str(row[4]) for row in trees))
    print('};\nstatic const BuildFixture buildFixtures[] = {')
    for case in cases: print('{'+','.join(map(str,case))+'},')
    print('};')
    print('static const BuildHashFixture buildHashFixtures[] = {')
    for count,nodes,digest in hashes:
        print(f'{{{count},{nodes},UINT64_C({digest})}},')
    print('};')


if __name__=='__main__':
    main()
