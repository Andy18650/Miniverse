#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "miniverse/world.h"
#include "miniverse/blocks.h"

chunkNode* chunkList;

int initWorld(uint32_t chunkListSize){
    chunkList = malloc(chunkListSize * sizeof(chunkNode));
    if (chunkList == NULL){
        return 0;
    }
    for (int i = 0; i < chunkListSize ; i++){
        chunkList[i].chunkData.status = 0;
        chunkList[i].chunkData.fillBlock = BLOCK_NULL;
        chunkList[i].chunkData.blockData = NULL;
        chunkList[i].chunkAddress = -1;
        chunkList[i].nextChunk = i+1;
    }
    chunkList[chunkListSize-1].nextChunk = -1;

    return 1;
}

uint16_t getblock(int16_t x, int16_t y, int16_t z){
    chunkNode currentNode;
    printf("chunk data size:%d, chunk Node size: %d",sizeof(chunk),sizeof(chunkNode));
}