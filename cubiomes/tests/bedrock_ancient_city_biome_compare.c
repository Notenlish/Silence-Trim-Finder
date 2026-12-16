/* Line-oriented helper for the read-only saved-biome comparison script.
 * Input: block-X block-Z saved-biome-ID, one sample per line. Output adds
 * conservative certificate and reference-guided estimate statuses/results. */
#include "bedrock_noise.h"
#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    if(argc!=2) { fprintf(stderr,"usage: %s <unsigned-seed>\n",argv[0]); return 2; }
    char *end=NULL;
    errno=0;
    unsigned long long parsed=strtoull(argv[1],&end,10);
    if(errno || !end || *end || !*argv[1] || *argv[1]=='-') return 2;
    uint64_t seed=(uint64_t)parsed;
    BedrockAncientCityClimateModel model;
    if(initBedrockAncientCityClimateModel(MCBE_1_19_0,&model,seed)!=BEDROCK_OK) return 2;
    int x,z,biome;
    char line[128],extra;
    while(fgets(line,sizeof(line),stdin))
    {
        if(sscanf(line,"%d %d %d %c",&x,&z,&biome,&extra)!=3)
        { fprintf(stderr,"invalid input record\n"); return 2; }
        Pos3 lattice;
        int64_t parameters[6];
        int certified=-1,estimated=-1;
        int status=selectBedrockAncientCityStoredBiomeLatticeModel(MCBE_1_19_0,
            (uint32_t)seed,x,z,&lattice);
        if(status==BEDROCK_OK)
            status=sampleBedrockClimatePointModel(&model.backing,lattice.x,lattice.y,lattice.z,parameters);
        if(status!=BEDROCK_OK) { fprintf(stderr,"sampling failed at %d,%d: %d\n",x,z,status); return 1; }
        int cs=certifyBedrockAncientCityDeepDarkModel(MCBE_1_19_0,1,parameters,&certified);
        int es=estimateBedrockAncientCityDeepDarkClimateModel(MCBE_1_19_0,parameters,&estimated);
        printf("%d %d %d %d %d %d %d\n",x,z,biome,cs,certified,es,estimated);
    }
    if(ferror(stdin)) { fprintf(stderr,"input read failed\n"); return 2; }
    return 0;
}
