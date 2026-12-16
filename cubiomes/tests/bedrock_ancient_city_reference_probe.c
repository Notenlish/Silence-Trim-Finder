/* Build separately against cubiomes-bedrock commit b790b76, with the three
 * camp entries removed from its structures pool to match 1.19.0.5, and cave.c.
 * This file is not linked into the library and uses the reference API. */
#include "finders.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    if(argc!=4) return 1;
    Piece pieces[512];
    int count=getAncientCityPieces(pieces,512,MC_1_19,strtoull(argv[1],0,0),atoi(argv[2]),atoi(argv[3]));
    printf("%d\n",count);
    for(int i=0;i<count;i++)
    {
        const Piece *p=pieces+i;
        printf("%s %d %d %d %d %d %d %d %d %d %u %d\n",p->name,
            p->pos.x,p->pos.y,p->pos.z,p->bb.minX,p->bb.minY,p->bb.minZ,
            p->bb.maxX,p->bb.maxY,p->bb.maxZ,p->rot,p->depth);
    }
    return 0;
}
