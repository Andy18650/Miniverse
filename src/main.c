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

    int a =257,b=1;
    int *p_a=&a,*p_b=&b;
    printf("&p_a:0x%x,p_b:0x%x,0x%x\n",&p_a,p_b,sizeof(p_a));
    int arr[64];
    printf("0x%x,0x%x,0x%x,0x%x\n",&arr,&(arr[0]),arr,(&arr)[2]);

    // srand(0);
    // for (int i = 0; i < 100; i++){
    //     uint16_t x = rand()+0x1000;
    //     uint16_t y = rand();
    //     uint16_t z = rand();
    //     getBlock(x,y,z,0,0,0);
    // }
    initChunks();

    initGLParameters();
    initBuffers();
    initShaderProgram();
    initAttributes();



	while (!isCloseRequested())
	{
        prepare();
        render();
		updateDisplay();
        break;
	}
	closeDisplay();
}
