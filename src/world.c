#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "miniverse/world.h"
#include "miniverse/chunk.h"
#include "miniverse/blocks.h"

region regions[256*256*256];

int initWorld(){
    return 1;
}

uint16_t getBlock(int16_t x, int16_t y, int16_t z,uint8_t subX, uint8_t subY,uint8_t subZ){
    uint32_t regionID = ((x>>8) & 0xff) | (z & 0xff00) | ((y & 0xff00)<<8);

    region currentRegion = regions[regionID];
    if (currentRegion.status == 0){
        currentRegion.chunkList = malloc(64*sizeof(chunk));
        for (int i = 0 ; i < 64 ; i++){
            currentRegion.chunkList[i].status = 0;
            currentRegion.chunkList[i].fillBlock = BLOCK_NULL;
            currentRegion.chunkList[i].blockData = NULL;
        }
        currentRegion.status = 1;
    }
    uint8_t chunkID = ((x>>6) & 0x03) | ((z & 0xc0) >> 4) | ((y & 0xc0) >>2);
    chunk currentChunk = currentRegion.chunkList[chunkID];
    uint32_t blockID = (x & 0x3f) | ((z & 0x3f) << 6) | ((y & 0x3f) << 12);
    uint8_t subBlockID = (subY << 4) | (subZ << 2) | subX;
    switch (currentChunk.status)
    {
    case 0:
        if (y < 0){
            return BLOCK_STONE;
        }else{
            return BLOCK_AIR;
        }
        break;
    case 1:
        return BLOCK_AIR;
    case 2:
        return currentChunk.fillBlock;
    case 3:
        return currentChunk.blockData[blockID];
    default:
        printf ("Unimplemented chunk type!\n");
        return BLOCK_NULL;
        break;
    }
}

chunk* getChunkPointer(uint16_t x, uint16_t y, uint16_t z){
    uint32_t regionID = ((x>>8) & 0xff) | (z & 0xff00) | ((y & 0xff00)<<8);
    region currentRegion = regions[regionID];
    if (currentRegion.status == 0){
        currentRegion.chunkList = malloc(64*sizeof(chunk));
        for (int i = 0 ; i < 64 ; i++){
            currentRegion.chunkList[i].status = 0;
            currentRegion.chunkList[i].fillBlock = BLOCK_NULL;
            currentRegion.chunkList[i].blockData = NULL;
        }
        currentRegion.status = 1;
    }
    uint8_t chunkID = ((x>>6) & 0x03) | ((z & 0xc0) >> 4) | ((y & 0xc0) >>2);
    chunk currentChunk = currentRegion.chunkList[chunkID];
    return &currentRegion.chunkList[chunkID];
}

void initChunk(uint16_t x, uint16_t y, uint16_t z){
    uint32_t regionID = ((x>>8) & 0xff) | (z & 0xff00) | ((y & 0xff00)<<8);
    region currentRegion = regions[regionID];
    if (currentRegion.status == 0){
        currentRegion.chunkList = malloc(64*sizeof(chunk));
        for (int i = 0 ; i < 64 ; i++){
            currentRegion.chunkList[i].status = 0;
            currentRegion.chunkList[i].fillBlock = BLOCK_NULL;
            currentRegion.chunkList[i].blockData = NULL;
        }
        currentRegion.status = 1;
    }
    uint8_t chunkID = ((x>>6) & 0x03) | ((z & 0xc0) >> 4) | ((y & 0xc0) >>2);
    chunk currentChunk = currentRegion.chunkList[chunkID];
    if (currentChunk.status != 0){
        return;
    }else{
        currentChunk.blockData = malloc(128*64*64*64*sizeof(uint16_t));
        for (int i = 0; i < 128*64*64 ; i++){
            currentChunk.blockData[i] = BLOCK_STONE;
        }
        currentChunk.status = 3;
        printf("changed chunk status\n");
        printf("currentChunk %x, status:%d\n",&currentChunk,currentChunk.status);
        printf("target %x, status:%d\n",&currentRegion.chunkList[chunkID],currentRegion.chunkList[chunkID].status);
        return;
    }
    
}