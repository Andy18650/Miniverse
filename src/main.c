#include <stdio.h>
#include <stdlib.h>
#include <glad/glad.h>

#include "miniverse/display.h"
#include "miniverse/world.h"
#include "miniverse/renderer.h"

    #define typename(x) _Generic((x),                                                 \
            _Bool: "_Bool",                  unsigned char: "unsigned char",          \
             char: "char",                     signed char: "signed char",            \
        short int: "short int",         unsigned short int: "unsigned short int",     \
              int: "int",                     unsigned int: "unsigned int",           \
         long int: "long int",           unsigned long int: "unsigned long int",      \
    long long int: "long long int", unsigned long long int: "unsigned long long int", \
            float: "float",                         double: "double",                 \
      long double: "long double",                   char *: "pointer to char",        \
           void *: "pointer to void",                int *: "pointer to int",         \
          default: "other")


void test(){
    int a[3][3] = {{1,2,3},{3,4},{5,6}};

    for (int i = 0 ; i < 6 ; i++ ){
        // for (int j = 0 ; j < 2 ; j++){
            printf("%d\n",((int *)a)[i]);
        // }
    }
}
int main(){

	// printf("Starting Miniverse...\n");


	// if(initDisplay()==-1){
	// 	printf("display initialization failed!\n");
	// 	return -1;
	// }
    // if (!initWorld()){
    //     printf("world initialization failed!\n");
	// 	return -1;
    // }
    // initChunks();

    // initGLParameters();
    // initBuffers();
    // initShaderProgram();
    // initAttributes();

    uint32_t x = 28 >> 2 & 3;
    int16_t y = (int16_t)x;
    uint32_t z = 1-2;
    printf("x: %d\n",x);
    printf("y: %d\n",y);
    printf("z: %u\n",z);


	// while (!isCloseRequested())
	// {
    //     prepare();
    //     render();
	// 	updateDisplay();
    //     // break;
	// }
	// closeDisplay();
}
