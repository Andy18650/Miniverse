
#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>
#include "linmath.h"

#include "miniverse/display.h"
#include "miniverse/renderer.h"

static const char* shaderDir = "shaders/";

static const vertex vertices[3] =
{
    { -0.6f, -0.4f, 1.f, 0.f, 0.f },
    {  0.6f, -0.4f, 0.f, 1.f, 0.f },
    {   0.f,  0.6f, 0.f, 0.f, 1.f }
};

static const uint32_t blockVertices[1] =
{
0
};

void initGLParameters(){
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glFrontFace(GL_CCW);
}

GLuint vertex_buffer, vao, vertex_shader, geometry_shader, fragment_shader, program;
GLint mvp_location, vpos_location, vcol_location, block_location;

    GLint status;
    char logbuffer[512];

void initBuffers(){
    initGLParameters();
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    //create vertex buffer
	glGenBuffers(1, &vertex_buffer);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 5, GL_FLOAT, GL_FALSE, 5 * sizeof(float),0);
    // printf("vbo: %d\n",vertex_buffer);
}

void initBlockBuffers(){
    glGenVertexArrays(1,&vao);
    glBindVertexArray(vao);
    //create vertex buffer
	glGenBuffers(1, &vertex_buffer);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(blockVertices), blockVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 1, GL_UNSIGNED_INT, GL_FALSE, 1 * sizeof(uint32_t),0);
}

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

void printAttributeError(GLenum err){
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

GLuint initShader(GLenum shaderType, char* shaderName){
    GLuint shader = glCreateShader(shaderType);

    char shaderFileName[strlen(shaderName)+strlen(shaderDir)+1];
    strcpy(shaderFileName,shaderDir);
    strcat(shaderFileName,shaderName);
    shaderFileName[strlen(shaderName)+strlen(shaderDir)]=0;
    // printf("%d\n%d\n%d\n,%s\n",strlen(shaderName),strlen(shaderDir),strlen(shaderName)+strlen(shaderDir)+1,shaderFileName);

    FILE* shaderFile = fopen(shaderFileName,"rb");
    if (shaderFile == NULL){
        printf("Cannot open shader File: %s\n",shaderFileName);
        fclose(shaderFile);
        return 0;
    }
    int shaderBufferSize = 10000;
    // char *shaderText = malloc(shaderBufferSize);
    char shaderTextBuffer[shaderBufferSize];
    char *shaderText = &shaderTextBuffer[0];
    // printf("shader file size: %d\n",shaderFileSize);
    int shaderFileSize = fread(shaderText, 1, shaderBufferSize, shaderFile);
    // printf("shader text size: %d\nshader text:\n%s\n",strlen(shaderText),shaderText);
    if (shaderFileSize==0){
        printf("Failed to read shader code!\n");
        fclose(shaderFile);
        // free(shaderText);
        return 0;
    }
    shaderText[shaderFileSize]=0;       //add a null character to make compilation successful
    // printf("shader file name is: %s\n",shaderFileName);
    // printf("shader text is: \n%s\n======================\n",shaderText);
    if (!feof(shaderFile)){
        printf("Shader source size larger than max allowed size (%d bytes)! Aborting\n",shaderBufferSize);
        fclose(shaderFile);
        // free(shaderText);
        return 0;
    }
    fclose(shaderFile);
    // printf("shader number is: %d\n",shader);

    glShaderSource(shader, 1, (const char * const*)&shaderText,NULL);
    glCompileShader(shader);

    //get shader compile status
    glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
    glGetShaderInfoLog(shader, 512, NULL, logbuffer);
    // printf("shader: %s state: %d, log: %s\n",shaderName, status, logbuffer);
    // free(shaderText);
    return shader;
}

void initShaderProgram(){
    GLint status;
    char logbuffer[512];
    //create vertex shader
    vertex_shader = initShader(GL_VERTEX_SHADER,"test.vert");
    //create geometry shader
    geometry_shader = initShader(GL_GEOMETRY_SHADER,"test.geom");
    //create fragment shader
    fragment_shader = initShader(GL_FRAGMENT_SHADER,"test.frag");
    //create shader program
    program = glCreateProgram();
	// printf("program: %d\n",program);
    glAttachShader(program, vertex_shader);
    glAttachShader(program, geometry_shader);
    glAttachShader(program, fragment_shader);
    glBindFragDataLocation(program, 0, "outColor");
    
    //link shader program
    glLinkProgram(program);

}

void initBlockShaderProgram(){
    GLint status;
    char logbuffer[512];
    //create vertex shader
    vertex_shader = initShader(GL_VERTEX_SHADER,"block.vert");
    //create geometry shader
    geometry_shader = initShader(GL_GEOMETRY_SHADER,"block.geom");
    //create fragment shader
    fragment_shader = initShader(GL_FRAGMENT_SHADER,"block.frag");
    //create shader program
    program = glCreateProgram();
    glAttachShader(program, vertex_shader);
    glAttachShader(program, geometry_shader);
    glAttachShader(program, fragment_shader);
    checkError("after attaching programs");
    glGetProgramiv(program, GL_ATTACHED_SHADERS, &status);
    glGetProgramInfoLog(program, 512, NULL, logbuffer);
    printf("attached shader number %d, log: %s\n", status, logbuffer);
    glBindFragDataLocation(program, 0, "outColor");
    printAttributeError(glGetError());

    //link shader program
    glLinkProgram(program);

    printAttributeError(glGetError());

    glGetProgramiv(program, GL_LINK_STATUS, &status);
    glGetProgramInfoLog(program, 512, NULL, logbuffer);
    if (status == GL_TRUE){
        printf("link succeeded!\n");
    }else if (status == GL_FALSE){
        printf("link failed\n");
    }else{
        printf("unknown link state!\n");
    }
    printf("program state: %d, log: %s\n", status, logbuffer);
}


void initAttributes(){
    //get attribute positions
    // printAttributeError(glGetError());
    mvp_location = glGetUniformLocation(program, "MVP");
    // printAttributeError(glGetError());
	// printf("mvp_location: %d\n",mvp_location);
    vpos_location = glGetAttribLocation(program, "vPos");
    // printAttributeError(glGetError());
	// printf("vpos_location:%d\n",vpos_location);
    vcol_location = glGetAttribLocation(program, "vCol");
	// printf("vcol_location:%d\n",vcol_location);
    glEnableVertexAttribArray(vpos_location);
    glVertexAttribPointer(vpos_location, 2, GL_FLOAT, GL_FALSE,
                          sizeof(vertices[0]), (void*) 0);

    // GLuint id;
    // glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &id);
    // printf("%d,%d,%d\n",vpos_location,id,vertex_buffer);
    // err = glGetError();

    glEnableVertexAttribArray(vcol_location);
    glVertexAttribPointer(vcol_location, 3, GL_FLOAT, GL_FALSE,
                          sizeof(vertices[0]), (void*) (sizeof(float) * 2));
}

void initBlockAttributes(){
    //get attribute positions
    // printAttributeError(glGetError());
    // mvp_location = glGetUniformLocation(program, "MVP");
    // printAttributeError(glGetError());
	// printf("mvp_location: %d\n",mvp_location);
    // vpos_location = glGetAttribLocation(program, "vPos");
    // printAttributeError(glGetError());
	// printf("vpos_location:%d\n",vpos_location);
    checkError("before init Block Attributes");
    block_location = glGetAttribLocation(program, "block");
    checkError("afer getting block_location");
	printf("block_location:%d\n",block_location);
    glEnableVertexAttribArray(block_location);
    printAttributeError(glGetError());
    glVertexAttribPointer(block_location, 1, GL_UNSIGNED_INT, GL_FALSE,
                          sizeof(blockVertices[0]), (void*) 0);

    // GLuint id;
    // glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &id);
    // printf("%d,%d,%d\n",vpos_location,id,vertex_buffer);
    // err = glGetError();
    // printAttributeError(glGetError());

    // glEnableVertexAttribArray(vcol_location);
    // glVertexAttribPointer(vcol_location, 3, GL_FLOAT, GL_FALSE,
    //                       sizeof(vertices[0]), (void*) (sizeof(float) * 2));
    printAttributeError(glGetError());
}

void prepare(){
    glClearColor(0,0,0,1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void render(){
    mat4x4 m, p, mvp;

    float ratio = getRatio();

    mat4x4_identity(m);
    mat4x4_translate(m,(float) getTime()/10.0f,0,0);
    mat4x4_rotate_Z(m, m, (float) getTime());
    mat4x4_ortho(p, -ratio, ratio, -1.f, 1.f, 1.f, -1.f);
    mat4x4_mul(mvp, p, m);

    glUseProgram(program);
    // glUniformMatrix4fv(mvp_location, 1, GL_FALSE, (const GLfloat*) mvp);
    // glDrawArrays(GL_TRIANGLES, 0, 3);
    glDrawArrays(GL_POINTS,0,1);
}