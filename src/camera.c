#include <linmath.h>
#include <stdio.h>
#include <math.h>
#include "miniverse/display.h"

vec3 position;
float pitch,yaw=0;

mat4x4 viewMatrix;

extern controls keyState;
extern double deltaT;


void updateViewMatrix(){
    mat4x4_identity(viewMatrix);
    mat4x4_rotate_X(viewMatrix,viewMatrix,pitch);
    mat4x4_rotate_Y(viewMatrix,viewMatrix,yaw);
    mat4x4 translateMatrix;
    mat4x4_translate(translateMatrix,-position[0],-position[1],-position[2]);
    mat4x4_mul(viewMatrix,viewMatrix,translateMatrix);
    if (keyState.wState){
        position[2]-=1*cos(yaw)*deltaT;
        position[0]+=1*sin(yaw)*deltaT;
    }
    if(keyState.sState){
        position[2]+=1*cos(yaw)*deltaT;
        position[0]-=1*sin(yaw)*deltaT;
    }
    if (keyState.aState){
        position[0]-=1*cos(yaw)*deltaT;
        position[2]-=1*sin(yaw)*deltaT;
    }
    if(keyState.dState){
        position[0]+=1*cos(yaw)*deltaT;
        position[2]+=1*sin(yaw)*deltaT;
    }
    if (keyState.lShiftState){
        position[1]-=1*deltaT;
    }
    if(keyState.spaceState){
        position[1]+=1*deltaT;
    }
    yaw = (keyState.mouseX) /1000;
    pitch = (keyState.mouseY) /1000;
}

mat4x4* getViewMatrix(){

    return &viewMatrix;
}