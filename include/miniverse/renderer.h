#pragma once

GLuint initShader(GLenum shaderType, char* shaderFileName);

void initGLParameters();

void initBuffers();

void initChunks();

void initShaderProgram();

void initAttributes();

void prepare();

void render();