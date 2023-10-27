#pragma once

#include <stdint.h>
#include "miniverse/chunk.h"



typedef struct
{
    int8_t status;//0=uninisialized;1=initialized (more to be added)
    chunk *chunkList;
}region;

int initWorld();

uint16_t getBlock(int16_t x, int16_t y, int16_t z,uint8_t subX, uint8_t subY,uint8_t subZ);

void initChunk(uint16_t x, uint16_t y, uint16_t z);

chunk* getChunkPointer(uint16_t x, uint16_t y, uint16_t z);