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
    int8_t status;//0=uninisialized;1=initialized (more to be added)
    chunk *chunkList;
}region;

int initWorld();

uint16_t getBlockFromChunk(chunk currentChunk);

uint16_t getBlock(int16_t x, int16_t y, int16_t z,uint8_t subX, uint8_t subY,uint8_t subZ);