#include <stdint.h>
#include <stdio.h>

#include "miniverse/world.h"

region worldRegions[256*256*256];

uint16_t getblock(int16_t x, int16_t y, int16_t z){
    printf("region address: %x\n", (((uint16_t)x)&0xff00)>>8|(((uint32_t)y)&0xff00)<<8|z&0xff00);
    region tempregion = worldRegions[(uint32_t)x >>8+(uint32_t)y >>8+(uint32_t)z >>8];
    printf("block address: %x,%x,%x\n", (uint16_t)x &0xff,(uint16_t)y & 0xff,(uint16_t)z &0xff);
    printf("%d\n",sizeof(region));
    printRegion(tempregion);
}

void printRegion(region tempRegion){
    printf("X:%x,Y:%x,Z:%x\n",tempRegion.worldX,tempRegion.worldY,tempRegion.worldZ);
    printf("block Data pointer: %d\n",tempRegion.chunks);
}