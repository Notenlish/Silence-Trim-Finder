/* Reference-guided 1.18 base terrain estimate at four 1.19 city-overlap roofs.
 * This is a diagnostic, NOT 1.19 game evidence. It omits structure adaptation,
 * blending, surface and population writes, and the 1.18 terrain model itself is
 * experimental. World seed 1 and coordinates are specific to the saved sample.
 */
#include "bedrock_noise.h"
#include <stdio.h>

static BedrockTerrainState state;
static BedrockSolidDensityGrid grid;

static int chunk(int block)
{
    return block >= 0 ? block/16 : -1-((-1-block)/16);
}

int main(void)
{
    static const int points[][3] = {
        {3205,23,-4354},{3205,23,-4353},{3205,23,-4352},
        {3200,23,-4354},{3200,23,-4353},{3200,23,-4352},
        {3174,24,-4350},{3174,24,-4349},{3174,24,-4348},
        {3169,24,-4350},{3169,24,-4349},{3169,24,-4348},
    };
    BedrockTerrainMetadata metadata={0};
    metadata.top=320; metadata.seaLevel=63; metadata.allowFluidUpdate=1;
    if (initBedrockTerrainStateModel(MCBE_1_18_30,&state,1)!=BEDROCK_OK)
        return 1;
    for (unsigned i=0;i<sizeof(points)/sizeof(*points);i++)
    {
        int x=points[i][0],y=points[i][1],z=points[i][2];
        int cx=chunk(x),cz=chunk(z);
        if (generateBedrockTerrainGridModel(&state,cx,cz,-64,320,NULL,NULL,&grid)!=BEDROCK_OK)
            return 1;
        BedrockTerrainBlockResult out;
        if (sampleBedrockTerrainBlockModel(&state,&grid,&metadata,
                x-cx*16,y+64,z-cz*16,&out)!=BEDROCK_OK)
            return 1;
        printf("%d %d %d block=%d density=%g\n",x,y,z,out.block,out.selection.fluid.density);
    }
    return 0;
}
