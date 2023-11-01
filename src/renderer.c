
#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>
#include "linmath.h"

#include "miniverse/display.h"
#include "miniverse/renderer.h"
#include "miniverse/camera.h"
#include "miniverse/chunk.h"
#include "miniverse/world.h"

static const char* shaderDir = "shaders/";

static const int renderDistance = 2;

GLuint VBO, VAO, vertexShader, geometryShader, fragmentShader, chunkShaderProgram;
GLint mvp_location, block_location;

extern mat4x4 viewMatrix;

static renderChunk *visibleChunks;
static renderChunk *firstVisibleChunk;
static renderChunk *firstFreeChunk;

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
}

int loadChunk(int16_t x, int16_t y, int16_t z){
    if(firstFreeChunk == NULL){
        printf("render chunk linked list is full!\n");
        return 0; // for failure
    }
    initChunk(x, y, z);
    chunk *chunkToLoad = getChunkPointer(x, y, z);
    printf("chunkStatus:%d\n",chunkToLoad->status);
    renderChunk *renderChunkToLoad = firstFreeChunk;
    // printf("%x\n",renderChunkToLoad);
    firstFreeChunk = firstFreeChunk->nextRenderChunk;
    printf("creating render chunk!\n");
    createRenderChunk(renderChunkToLoad,chunkToLoad);
    renderChunkToLoad->offsetX = x;
    renderChunkToLoad->offsetY = y;
    renderChunkToLoad->offsetZ = z;
    renderChunkToLoad->nextRenderChunk = firstVisibleChunk;
    firstVisibleChunk = renderChunkToLoad;
    return 1; // for success
}

void initChunks(){
    uint32_t visibleChunkNumber = renderDistance*renderDistance*renderDistance*8;
    visibleChunks = malloc(visibleChunkNumber*sizeof(renderChunk));
    firstVisibleChunk = NULL;
    firstFreeChunk = visibleChunks;
    for (int i = 0;i<visibleChunkNumber-1;i++){
        visibleChunks[i].nextRenderChunk = &(visibleChunks[i+1]);
    }
    visibleChunks[visibleChunkNumber].nextRenderChunk = NULL;
    loadChunk(0,0,0);
}

void initBuffers(){
    glGenVertexArrays(1,&VAO);
    glBindVertexArray(VAO);
    //create vertex buffer
	glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    uint32_t blockVertices[1] = {0};
    glBufferData(GL_ARRAY_BUFFER, sizeof(blockVertices), blockVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribIPointer(0, 1, GL_UNSIGNED_INT, 0, (void *)0);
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
    chunkShaderProgram = glCreateProgram();
    glAttachShader(chunkShaderProgram, vertexShader);
    glAttachShader(chunkShaderProgram, geometryShader);
    glAttachShader(chunkShaderProgram, fragmentShader);

    glBindFragDataLocation(chunkShaderProgram, 0, "outColor");

    //link shader program
    glLinkProgram(chunkShaderProgram);
}

void initAttributes(){
    block_location = glGetAttribLocation(chunkShaderProgram, "block");
    glEnableVertexAttribArray(block_location);
    // printf("block location:%d\n",block_location);
    // glVertexAttribPointer(block_location, 1, GL_UNSIGNED_INT, GL_FALSE,
    //                       sizeof(blockVertices[0]), (void*) 0);
    mvp_location = glGetUniformLocation(chunkShaderProgram,"MVP");
}

void prepare(){
    glClearColor(0,0,0,1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

// pseudocode for world render

void renderTheWorld(){
    mat4x4 m;
    mat4x4 p;
    mat4x4_perspective(p,45,getRatio(),0.5f,500.0f);

    mat4x4 mvp,mv;

    glUseProgram(chunkShaderProgram);
    renderChunk *currentChunk = firstVisibleChunk;
    while(currentChunk != NULL){
        mat4x4_translate(m,-currentChunk->offsetX,-currentChunk->offsetY,-currentChunk->offsetZ);
        mat4x4_mul(mv,viewMatrix,m);
        mat4x4_mul(mvp, p, mv);
        glUniformMatrix4fv(mvp_location,1,GL_FALSE,(const GLfloat*)mvp);
        glBindVertexArray(currentChunk->VAO);
        glDrawArrays(GL_POINTS,0,currentChunk->visibleBlockNumber);
        currentChunk = currentChunk->nextRenderChunk;
    }
    // for(chunk chunkToRender in loadedchunks){
    //     mat4x4_translate(m,-chunkBaseLocation);
    //     mat4x4_mul(mv,v,m);
    //     mat4x4_mul(mvp, p, mv);
    //     glUniformMatrix4fv(mvp_location,1,GL_FALSE,(const GLfloat*)mvp);
    //     glBindVertexArray(chunk.VAO);
    //     glDrawArrays(GL_POINTS,0,chunk.visibleBlockNumber);
    // }
    glBindVertexArray(0);
}

//

void render(){
    // renderTheWorld();
    // return;
    mat4x4 m, p, mv, mvp;

    float ratio = getRatio();

    updateViewMatrix();

    // mat4x4_identity(m);
    // mat4x4_translate(m,0,0,-(float) getTime()/10.0f-0.25f);
    mat4x4_translate(m,0,0,-5.0f);
    // mat4x4_rotate_Z(m, m, (float) getTime()/2);
    // mat4x4_rotate_X(m,m,(float) getTime()/4);
    // mat4x4_rotate_Y(m,m,(float) getTime());
    mat4x4_perspective(p,45,ratio,0.5f,500.0f);
    // mat4x4_ortho(p, -ratio, ratio, -1.2f, 1.f, 1.f, -1.f);
    mat4x4_mul(mv,viewMatrix,m);
    mat4x4_mul(mvp, p, mv);

    glUseProgram(chunkShaderProgram);
    glUniformMatrix4fv(mvp_location,1,GL_FALSE,(const GLfloat*)mvp);
    glDrawArrays(GL_POINTS,0,1);
}