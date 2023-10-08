#pragma once

#include <stdint.h>


/*
    each chunk is 64x64x64 block in size, unlike 16x16x256 in Minecraft
*/
typedef struct
{
    int8_t status;//0=uninitialized;1=empty(filled with air);2=filled(with fillBlock);3=normal;4=sparse(unimplemented);5=difference(unimplemented)
    uint16_t fillBlock;
    uint16_t *blockData;
}chunk;


typedef struct
{
    int8_t worldX,worldY,worldZ;
    chunk *chunks[64];
}region;

uint16_t getblock(int16_t x, int16_t y, int16_t z);

void printRegion(region tempRegion);

int isRegionInitialized(int8_t x,int8_t y,int8_t z);