#include <linmath.h>
#include <stdio.h>

vec3 position;
float pitch,yaw;

mat4x4 viewMatrix;

void updateViewMatrix(){
    mat4x4_identity(viewMatrix);
    mat4x4_rotate_X(viewMatrix,viewMatrix,pitch);
    mat4x4_rotate_Y(viewMatrix,viewMatrix,yaw);
    mat4x4 translateMatrix;
    mat4x4_translate(translateMatrix,-position[0],-position[1],-position[2]);
    mat4x4_mul(viewMatrix,viewMatrix,translateMatrix);
    // printf("%f,%f,%f\n",position[0],position[1],position[2]);
    // position[1]+=0.01;
    // yaw += 0.005;
    // pitch+= 0.01;
}

mat4x4* getViewMatrix(){

    return &viewMatrix;
}