#pragma once

#include <stdint.h>

#include <glad/glad.h>

/*
    each chunk is 64x64x64 block in size, unlike 16x16x256 in Minecraft
*/
typedef struct
{
    int8_t status;//0=uninitialized;1=empty(filled with air);2=filled(with fillBlock);3=normal;4=sparse(unimplemented);5=difference(unimplemented)
    uint16_t fillBlock;
    uint16_t *blockData;

}chunk;

typedef struct renderChunk{
    GLuint VAO;
    GLuint VBO;
    uint32_t offsetX, offsetY,offsetZ;
    uint32_t visibleBlockNumber;
    struct renderChunk* nextRenderChunk;
}renderChunk;

int createRenderChunk(renderChunk *thisRenderChunk, chunk *thisChunk);