#include <stdint.h>
#include <stdio.h>

#include "miniverse/chunk.h"
#include "miniverse/blocks.h"

int createRenderChunk(renderChunk *thisRenderChunk, chunk *thisChunk){
    if(thisChunk->status == 0){
        printf("Chunk uninitialized! Cannot generate render data.\n");
        return 0;
    }else if (thisChunk->status != 3){
        printf("Chunk format unsupported! Cannot gemerate render data.\n");
        return 0;
    }
    uint16_t *blockData = thisChunk->blockData;
    uint8_t x=0,y=0,z=0;
    do{
        do{
            do{
                x+=4;
                if (blockData[((uint32_t)x)|((uint32_t)z << 8)|((uint32_t)y << 16)] == BLOCK_RESERVED)
                    continue;
                }while(x>0);
            z+=4;
        }while(z>0);
        y+=4;
    }while(y>0);

}