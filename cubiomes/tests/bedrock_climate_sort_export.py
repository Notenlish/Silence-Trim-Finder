"""Generate native-ordering vectors using Microsoft's versioned sort source.

Requires a local, unmodified MSVC STL vs-2022-17.1 algorithm header. Compiles
only selected standard-library templates plus a synthetic test driver; it
does not run game code or include the repository C ordering implementation.
Python computes native comparator keys independently with integer arithmetic.
The complete Microsoft license is in LICENSES/Microsoft-STL.txt.
"""
import argparse
import hashlib
from pathlib import Path
import subprocess
import tempfile

EXPECTED='30c86c1609b68ac56c3e1add17402254c759c6b9bb92a531e97133a3f23e448e'
MASK=(1<<64)-1


def signed(x):
    x &= MASK
    return x-(1<<64) if x&(1<<63) else x


def midpoint(low,high):
    s=signed(low+high)
    return -(abs(s)//2) if s<0 else s//2


def records():
    result=[]
    for i in range(129):
        base=i%19
        row=[]
        for axis in range(7):
            center=((base*17+axis*13)%23)-11
            width=(base+axis)%3
            row.append((center-width,center+width))
        result.append(row)
    result[-4]=[(-(1<<63),-(1<<63))]*7
    result[-3]=[((1<<63)-1,(1<<63)-1)]*7
    result[-2]=[(-(1<<63),(1<<63)-1)]*7
    result[-1]=[(-3,-2),(2,3),(0,1),(-1,0),(0,0),(-7,7),(-10,10)]
    return result


def literal(x):
    if x==-(1<<63): return 'INT64_MIN'
    if x==(1<<63)-1: return 'INT64_MAX'
    return f'INT64_C({x})'


def key(row,axis,mode):
    mids=[midpoint(*interval) for interval in row]
    if mode==2:
        return [signed(sum(mids))]+[0]*6
    if mode==1:
        mids=[signed(abs(x)) for x in mids]
    return mids[axis:]+mids[:axis]


def function(source,name):
    marker=source.index(name+'(')
    start=source.rfind('template <',0,marker)
    opening=source.index('{',marker)
    depth=1
    end=opening+1
    while depth:
        depth += (source[end]=='{')-(source[end]=='}')
        end+=1
    return source[start:end]


def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--algorithm',required=True,type=Path)
    parser.add_argument('--compiler',default='C:/msys64/mingw64/bin/g++.exe')
    args=parser.parse_args()
    data=args.algorithm.read_bytes()
    # Downloads may preserve LF or convert to CRLF: canonical source is LF.
    canonical=data.replace(b'\r\n',b'\n')
    if hashlib.sha256(canonical).hexdigest()!=EXPECTED:
        raise ValueError('MSVC algorithm header does not match pinned source')
    source=canonical.decode()
    names=['_Push_heap_by_index','_Pop_heap_hole_by_index','_Pop_heap_hole_unchecked',
           '_Pop_heap_unchecked','_Make_heap_unchecked','_Sort_heap_unchecked',
           '_Insertion_sort_unchecked','_Med3_unchecked','_Guess_median_unchecked',
           '_Partition_by_median_guess_unchecked','_Sort_unchecked']
    templates='\n'.join(function(source,n) for n in names)
    preamble=r'''
// Extracted templates: Copyright (c) Microsoft Corporation.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// License: repository LICENSES/Microsoft-STL.txt.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <utility>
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
'''
    keys=[]
    for mode in range(3):
        for axis in range(7):
            keys.append('{'+','.join('{'+','.join(literal(v) for v in key(row,axis,mode))+'}' for row in records())+'}')
    driver='}\nstatic const int64_t keys[21][129][7]={'+','.join(keys)+'};\n'
    driver+=r'''
int main() {
 for(int heap=0;heap<2;heap++) {
  std::cout << "static const SortFixture " << (heap?"heapFixtures":"sortFixtures") << "[] = {\n";
  for(int mode=0;mode<3;mode++) for(int axis=0;axis<7;axis++)
    for(int n: {0,1,2,9,32,33,41,42,65,129}) for(int pattern=0;pattern<3;pattern++) {
      std::vector<uint32_t> v;
      for(int i=0;i<n;i++) v.push_back(pattern==0?i:pattern==1?n-1-i:(i+n/3)%n);
      auto cmp=[&](uint32_t a,uint32_t b) {
        for(int j=0;j<7;j++) {
          if(keys[mode*7+axis][a][j]!=keys[mode*7+axis][b][j])
            return keys[mode*7+axis][a][j]<keys[mode*7+axis][b][j];
        }
        return false;
      };
      if(n) {
        if(heap) {
          ref::_Make_heap_unchecked(v.data(),v.data()+n,cmp);
          ref::_Sort_heap_unchecked(v.data(),v.data()+n,cmp);
        } else ref::_Sort_unchecked(v.data(),v.data()+n,ptrdiff_t(n),cmp);
      }
      std::cout << '{' << mode << ',' << axis << ',' << n << ',' << pattern << ",{";
      if(!n) std::cout << '0';
      for(int i=0;i<n;i++) std::cout << (i?",":"") << v[i];
      std::cout << "}},\n";
    }
  std::cout << "};\n";
 }
}
'''
    with tempfile.TemporaryDirectory(prefix='cubiomes-msvc-sort-') as temp:
        cpp=Path(temp)/'oracle.cpp'
        exe=Path(temp)/'oracle.exe'
        cpp.write_text(preamble+templates+driver,encoding='ascii')
        subprocess.run([args.compiler,'-std=c++17','-O2',str(cpp),'-o',str(exe)],check=True)
        output=subprocess.check_output([str(exe)],text=True)
    print('/* Versioned MSVC sort templates / independent Python native keys. */')
    print('static const BedrockClimateTreeNode sortNodes[] = {')
    for row in records():
        print('{{'+','.join('{'+literal(a)+','+literal(b)+'}' for a,b in row)+'},0,0,1},')
    print('};')
    print(output,end='')


if __name__=='__main__':
    main()
