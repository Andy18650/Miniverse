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