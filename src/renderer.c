
#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>
#include "linmath.h"

#include "miniverse/display.h"
#include "miniverse/renderer.h"

static const vertex vertices[3] =
{
    { -0.6f, -0.4f, 1.f, 0.f, 0.f },
    {  0.6f, -0.4f, 0.f, 1.f, 0.f },
    {   0.f,  0.6f, 0.f, 0.f, 1.f }
};


GLuint vertex_buffer, vertex_shader, geometry_shader, fragment_shader, program;
GLint mvp_location, vpos_location, vcol_location;

void initBuffers(){
    //create vertex buffer
	glGenBuffers(1, &vertex_buffer);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    printf("vbo: %d\n",vertex_buffer);
}

void initShaders(){
    GLint status;
    char logbuffer[512];
    //create vertex shader
    vertex_shader = glCreateShader(GL_VERTEX_SHADER);
	printf("vertex shader: %d\n",vertex_shader);
    int n = 1;
    const char** const arr= malloc(sizeof(char*)*n);
    arr[0] = vertex_shader_text;
    glShaderSource(vertex_shader, 1, arr, NULL);
    glCompileShader(vertex_shader);


    //get vertex shader compile status
    glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &status);
    glGetShaderInfoLog(vertex_shader, 512, NULL, logbuffer);
    printf("vertex shader state: %d, log: %s\n", status, logbuffer);

    //create geometry shader
    geometry_shader = glCreateShader(GL_GEOMETRY_SHADER);
    printf("geometry shader: %d\n",geometry_shader);
    glShaderSource(geometry_shader,1,&geometry_shader_text,NULL);
    glCompileShader(geometry_shader);

    //get geometry shader compile status
    glGetShaderiv(geometry_shader, GL_COMPILE_STATUS, &status);
    glGetShaderInfoLog(geometry_shader, 512, NULL, logbuffer);
    printf("geometry shader state: %d, log: %s\n", status, logbuffer);

    //create fragment shader
    fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
	printf("fragment shader: %d\n",fragment_shader);
    glShaderSource(fragment_shader, 1, &fragment_shader_text, NULL);
    glCompileShader(fragment_shader);

    //get fragment shader compile status
    glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &status);
    glGetShaderInfoLog(fragment_shader, 512, NULL, logbuffer);
    printf("fragment shader state: %d, log: %s\n", status, logbuffer);
 


    //create shader program
    program = glCreateProgram();
	printf("program: %d\n",program);
    glAttachShader(program, vertex_shader);
    glAttachShader(program, geometry_shader);
    glAttachShader(program, fragment_shader);
    glBindFragDataLocation(program, 0, "outColor");
    
    //link shader program
    glLinkProgram(program);
}

void printAttributeError(GLenum err){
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
	printf("mvp_location: %d\n",mvp_location);
    vpos_location = glGetAttribLocation(program, "vPos");
    printAttributeError(glGetError());
	printf("vpos_location:%d\n",vpos_location);
    vcol_location = glGetAttribLocation(program, "vCol");
    printAttributeError(glGetError());
	printf("vcol_location:%d\n",vcol_location);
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
    glClear(GL_COLOR_BUFFER_BIT);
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