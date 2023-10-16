#pragma once

typedef struct
{
    float x, y;
    float r, g, b;
} vertex;

GLuint initShader(GLenum shaderType, char* shaderFileName);

void initBuffers();

void initShaderProgram();

void initAttributes();

void prepare();

void render();

void initBlockAttributes();

void initBlockShaderProgram();

void initBlockBuffers();