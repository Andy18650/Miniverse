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

typedef struct region
{
    int8_t status;
    chunk[] *chunkList;
};


typedef struct
{
    chunk chunkData;
    uint32_t chunkAddress;
    uint32_t nextChunk;
}chunkNode;


int initWorld(uint32_t chunkListSize);

uint16_t getblock(int16_t x, int16_t y, int16_t z);