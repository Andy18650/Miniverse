
#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>
#include "linmath.h"

#include "miniverse/display.h"
#include "miniverse/renderer.h"
#include "miniverse/camera.h"
#include "miniverse/chunk.h"

static const char* shaderDir = "shaders/";

static const int renderDistance = 4;

GLuint VBO, VAO, vertexShader, geometryShader, fragmentShader, shaderProgram;
GLint mvp_location, block_location;

extern mat4x4 viewMatrix;

static uint32_t blockVertices[256*256*256];

extern int blockCount;

static renderChunk *visibleChunks;

void checkError(char * stage){
    printf("during stage: %s: ",stage);
    GLenum err = glGetError();
    switch (err)
    {
    case GL_NO_ERROR:
        printf("No error!\n");
        return;
    case GL_INVALID_ENUM:
        printf("invalude enum!\n");
        break;
    case GL_INVALID_VALUE:
        printf("invalid value!\n");
        break;
    case GL_INVALID_OPERATION:
        printf("invalid operation!\n");
        
        break;
    case GL_INVALID_FRAMEBUFFER_OPERATION:
        printf("invalid framebuffer operation!\n");
        break;
    default:
        printf("Unknown GL error!\n");
        break;
    }
    closeWindow();
}

void initGLParameters(){
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glFrontFace(GL_CCW);
    printf("blockCount:%d\n",blockCount);
    // checkError("initGlparameters");
}

void initChunks(){
    visibleChunks = malloc(renderDistance*renderDistance*renderDistance*sizeof(renderChunk));
    chunk testChunk;
    testChunk.blockData = malloc(10000);
    // printf("blockData: 0x%x\n",testChunk.blockData);
    uint16_t *blockDataPtr = testChunk.blockData;
    // printf("blockDataptr: 0x%x\n",blockDataPtr);
    // blockDataPtr+=10;
    // printf("modifying blockDataPtr...\n");
    // printf("blockDataptr: 0x%x\n",blockDataPtr);
    // printf("blockData: 0x%x\n",testChunk.blockData);

    for(uint32_t i = 0;i < 256*256*256;i++){
        blockVertices[i] = i;
    }
}

void initBuffers(){
    glGenVertexArrays(1,&VAO);
    glBindVertexArray(VAO);
    //create vertex buffer
	glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(blockVertices), blockVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribIPointer(0, 1, GL_UNSIGNED_INT, 0, (void *)0);

    uint32_t returnVertices[10];
    glGetBufferSubData(GL_ARRAY_BUFFER,0,sizeof(returnVertices),returnVertices);
    // for (int i = 0;i<10;i++){
    //     printf("%d ",returnVertices[i]);
    // }
    // printf("\n");
}

GLuint initShader(GLenum shaderType, char* shaderName){
    GLuint shader = glCreateShader(shaderType);

    char shaderFileName[strlen(shaderName)+strlen(shaderDir)+1];
    strcpy(shaderFileName,shaderDir);
    strcat(shaderFileName,shaderName);
    shaderFileName[strlen(shaderName)+strlen(shaderDir)]=0;
    FILE* shaderFile = fopen(shaderFileName,"rb");
    if (shaderFile == NULL){
        printf("Cannot open shader File: %s\n",shaderFileName);
        fclose(shaderFile);
        return 0;
    }
    int shaderBufferSize = 10000;
    char shaderTextBuffer[shaderBufferSize];
    char *shaderText = &shaderTextBuffer[0];
    int shaderFileSize = fread(shaderText, 1, shaderBufferSize, shaderFile);
    if (shaderFileSize==0){
        printf("Failed to read shader code!\n");
        fclose(shaderFile);
        return 0;
    }
    shaderText[shaderFileSize]=0;       //add a null character to make compilation successful
    if (!feof(shaderFile)){
        printf("Shader source size larger than max allowed size (%d bytes)! Aborting\n",shaderBufferSize);
        fclose(shaderFile);
        return 0;
    }
    fclose(shaderFile);
    // printf("shader number is: %d\n",shader);
    GLint status;
    char logbuffer[512];

    glShaderSource(shader, 1, (const char * const*)&shaderText,NULL);
    glCompileShader(shader);
    glGetShaderInfoLog(shader, 512, NULL, logbuffer);
    // printf("log:%s\n",logbuffer);
    return shader;
}

void initShaderProgram(){
    //create vertex shader
    vertexShader = initShader(GL_VERTEX_SHADER,"block.vert");
    //create geometry shader
    geometryShader = initShader(GL_GEOMETRY_SHADER,"block.geom");
    //create fragment shader
    fragmentShader = initShader(GL_FRAGMENT_SHADER,"block.frag");
    //create shader program
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, geometryShader);
    glAttachShader(shaderProgram, fragmentShader);

    glBindFragDataLocation(shaderProgram, 0, "outColor");

    //link shader program
    glLinkProgram(shaderProgram);
}

void initAttributes(){
    block_location = glGetAttribLocation(shaderProgram, "block");
    glEnableVertexAttribArray(block_location);
    // printf("block location:%d\n",block_location);
    // glVertexAttribPointer(block_location, 1, GL_UNSIGNED_INT, GL_FALSE,
    //                       sizeof(blockVertices[0]), (void*) 0);
    mvp_location = glGetUniformLocation(shaderProgram,"MVP");
}

void prepare(){
    glClearColor(0,0,0,1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

/* pseudocode for world render

void renderTheWorld(){
    mat4x4 m;
    mat4x4 v = camera.viewMatrix;
    mat4x4 p;
    mat4x4_perspective(p,45,ratio,0.5f,5.0f);

    mat4x4 mvp,mv;

    glUseShaderProgram(chunkShaderProgram)
    for(chunk chunkToRender in loadedchunks){
        mat4x4_translate(m,-chunkBaseLocation);
        mat4x4_mul(mv,v,m);
        mat4x4_mul(mvp, p, mv);
        glUniformMatrix4fv(mvp_location,1,GL_FALSE,(const GLfloat*)mvp);
        glDrawArrays(GL_POINTS,0,chunk.visibleBlockNumber);
    }
}

*/

void render(){
    mat4x4 m, p, mv, mvp;

    float ratio = getRatio();

    updateViewMatrix();

    mat4x4_identity(m);
    // mat4x4_translate(m,0,0,-(float) getTime()/10.0f-0.25f);
    mat4x4_translate(m,0,0,-50.0f);
    mat4x4_rotate_Z(m, m, (float) getTime()/2);
    mat4x4_rotate_X(m,m,(float) getTime()/4);
    mat4x4_rotate_Y(m,m,(float) getTime());
    mat4x4_perspective(p,45,ratio,0.5f,500.0f);
    // mat4x4_ortho(p, -ratio, ratio, -1.2f, 1.f, 1.f, -1.f);
    mat4x4_mul(mv,viewMatrix,m);
    mat4x4_mul(mvp, p, mv);

    glUseProgram(shaderProgram);
    glUniformMatrix4fv(mvp_location,1,GL_FALSE,(const GLfloat*)mvp);
    glDrawArrays(GL_POINTS,0,blockCount);
}