#include <stdint.h>
#include <stdio.h>

#include "miniverse/chunk.h"
#include "miniverse/blocks.h"

int createRenderChunk(renderChunk *thisRenderChunk, chunk *thisChunk){
    printf("hello?\n");
    if(thisChunk->status == 0){
        printf("Chunk uninitialized! Cannot generate render data.\n");
        return 0;
    }else if (thisChunk->status != 3){
        printf("Chunk format unsupported! Cannot gemerate render data.\n");
        return 0;
    }
    uint16_t *blockData = thisChunk->blockData;
    // printf("%x\n",blockData);
    // blockData+=1;
    // printf("%x\n",blockData);

    // uint32_t buffer[256*256*256];
    // uint32_t pointer = 0;

    // uint8_t x=0,y=0,z=0;
    // do{
    //     do{
    //         do{
    //             uint32_t blockID = ((uint32_t)x)|((uint32_t)z << 8)|((uint32_t)y << 16);
    //             printf("%d,%d,%d,blockID:%d\n",x,y,z,blockID);
    //             if (blockData[blockID] == BLOCK_RESERVED)
    //                 continue;
    //             for(uint8_t subX = 0;subX<4;subX++){
    //                 for(uint8_t subY = 0;subY < 4; subY++){
    //                     for(uint8_t subZ = 0;subZ < 4; subZ++){
    //                         uint8_t subBlockID = subX | subZ << 2 | subY <<4;
    //                         if ((blockData[blockID+subBlockID] != BLOCK_RESERVED) &&(blockData[blockID+subBlockID] != BLOCK_AIR)){
    //                             //we have a valid block
    //                             buffer[pointer] = ((uint32_t)(x | subX) )| (((uint32_t)(y | subY)) << 16) | (((uint32_t)(z | subZ)) << 8);
    //                             pointer++;
    //                         }
    //                     }
    //                 }
    //             }
    //             x+=4;
    //             }while(x>0);
    //         z+=4;
    //     }while(z>0);
    //     y+=4;
    // }while(y>0);
    return 1;// for success;

}