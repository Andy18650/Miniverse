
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


GLuint vertex_buffer, vao, vertex_shader, geometry_shader, fragment_shader, program;
GLint mvp_location, vpos_location, vcol_location;

void initBuffers(){
    glEnable(GL_DEPTH_TEST);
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
    // printf("%d\n%s\n",sizeof(shaderText),shaderText);
    int shaderFileSize = fread(shaderText, 1, shaderBufferSize, shaderFile);
    if (shaderFileSize==0){
        printf("Failed to read shader code!\n");
        fclose(shaderFile);
        // free(shaderText);
        return 0;
    }
    shaderText[shaderFileSize]=0;       //add a null character to make compilation successful
    // printf("shader text is: %s\n",shaderFileName);
    // printf("shader text is: \n%s\n======================\n",shaderText);
    if (!feof(shaderFile)){
        printf("Shader source size larger than max allowed size (%d bytes)! Aborting\n",shaderBufferSize);
        fclose(shaderFile);
        // free(shaderText);
        return 0;
    }
    fclose(shaderFile);
    // printf("shader number is: %d\n",shader);
    GLint status;
    char logbuffer[512];
    glShaderSource(shader, 1, (const char * const*)&shaderText,NULL);
    glCompileShader(vertex_shader);

    //get shader compile status
    glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &status);
    glGetShaderInfoLog(vertex_shader, 512, NULL, logbuffer);
    // printf("shader state: %d, log: %s\n", status, logbuffer);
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

void printAttributeError(GLenum err){
    return;
    switch (err)
    {
    case GL_NO_ERROR:
        printf("No error!\n");
        break;
    case GL_INVALID_ENUM:
        printf("invalude enum!\n");
        break;
    case GL_INVALID_VALUE:
        printf("invalid value!\n");
        break;
    case GL_INVALID_OPERATION:
        printf("invalid operation!\n");
        closeWindow();
        break;
    case GL_INVALID_FRAMEBUFFER_OPERATION:
        printf("invalid framebuffer operation!\n");
        break;
    default:
        printf("Unknown GL error!\n");
        break;
    }
}

void initAttributes(){
    //get attribute positions
    printAttributeError(glGetError());
    mvp_location = glGetUniformLocation(program, "MVP");
    printAttributeError(glGetError());
	// printf("mvp_location: %d\n",mvp_location);
    vpos_location = glGetAttribLocation(program, "vPos");
    printAttributeError(glGetError());
	// printf("vpos_location:%d\n",vpos_location);
    vcol_location = glGetAttribLocation(program, "vCol");
    printAttributeError(glGetError());
	// printf("vcol_location:%d\n",vcol_location);
    glEnableVertexAttribArray(vpos_location);
    printAttributeError(glGetError());
    glVertexAttribPointer(vpos_location, 2, GL_FLOAT, GL_FALSE,
                          sizeof(vertices[0]), (void*) 0);

    // GLuint id;
    // glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &id);
    // printf("%d,%d,%d\n",vpos_location,id,vertex_buffer);
    // err = glGetError();
    printAttributeError(glGetError());

    glEnableVertexAttribArray(vcol_location);
    glVertexAttribPointer(vcol_location, 3, GL_FLOAT, GL_FALSE,
                          sizeof(vertices[0]), (void*) (sizeof(float) * 2));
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
    glUniformMatrix4fv(mvp_location, 1, GL_FALSE, (const GLfloat*) mvp);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}