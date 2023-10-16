#include <stdio.h>
#include <stdlib.h>
#include <glad/glad.h>

#include "miniverse/display.h"
#include "miniverse/world.h"
#include "miniverse/renderer.h"


int main(){

	printf("Starting Miniverse...\n");
    if (!initWorld()){
        printf("world initialization failed!\n");
		return -1;
    }

	if(initDisplay()==-1){
		printf("display initialization failed!\n");
		return -1;
	}
    // srand(0);
    // for (int i = 0; i < 100; i++){
    //     uint16_t x = rand()+0x1000;
    //     uint16_t y = rand();
    //     uint16_t z = rand();
    //     getBlock(x,y,z,0,0,0);
    // }

    // initBuffers();
    // initShaderProgram();
    // initAttributes();
    initBlockBuffers();
    initBlockShaderProgram();
    initBlockAttributes();

	while (!isCloseRequested())
	{
        prepare();
        render();
		updateDisplay();
	}
	closeDisplay();
}
