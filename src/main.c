#include <stdio.h>
#include <stdlib.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "linmath.h"

#include "miniverse/display.h"
#include "miniverse/world.h"

static const struct
{
    float x, y;
    float r, g, b;
} vertices[3] =
{
    { -0.6f, -0.4f, 1.f, 0.f, 0.f },
    {  0.6f, -0.4f, 0.f, 1.f, 0.f },
    {   0.f,  0.6f, 0.f, 0.f, 1.f }
};

static const char* vertex_shader_text =
"#version 330\n"
"uniform mat4 MVP;\n"
"in vec3 vCol;\n"
"in vec2 vPos;\n"
"out vec3 color;\n"
"void main()\n"
"{\n"
"    gl_Position = MVP * vec4(vPos, 0.0, 1.0);\n"
"    color = vCol;\n"
"}\n";
 
static const char* fragment_shader_text =
"#version 330\n"
"in vec3 color;\n"
"out vec4 outColor;\n"
"void main()\n"
"{\n"
"    outColor = vec4(color, 1.0);\n"
"}\n";

int main(){

    GLuint vertex_buffer, vertex_shader, fragment_shader, program;
    GLint mvp_location, vpos_location, vcol_location;
	
	printf("Starting Miniverse...\n");
    if (!initWorld()){
        printf("world initialization failed!\n");
		return -1;
    }

	if(initDisplay()==-1){
		printf("display initialization failed!\n");
		return -1;
	}

    srand(0);
    for (int i = 0; i < 100; i++){
        uint16_t x = rand()+0x1000;
        uint16_t y = rand();
        uint16_t z = rand();
        getBlock(x,y,z,0,0,0);
    }

    //create vertex buffer
	glGenBuffers(1, &vertex_buffer);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    printf("vbo: %d\n",vertex_buffer);
 
    GLint status;
    
    //create shaders
    vertex_shader = glCreateShader(GL_VERTEX_SHADER);
	printf("vertex shader: %d\n",vertex_shader);
    glShaderSource(vertex_shader, 1, &vertex_shader_text, NULL);
    glCompileShader(vertex_shader);

    glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &status);

    char logbuffer[512];
    glGetShaderInfoLog(vertex_shader, 512, NULL, logbuffer);
    printf("vertex shader state: %d, log: %s\n", status, logbuffer);

 
    fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
	printf("fragment shader: %d\n",fragment_shader);
    glShaderSource(fragment_shader, 1, &fragment_shader_text, NULL);
    glCompileShader(fragment_shader);

    glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &status);

    glGetShaderInfoLog(fragment_shader, 512, NULL, logbuffer);
    printf("fragment shader state: %d, log: %s\n", status, logbuffer);
 
    program = glCreateProgram();
	printf("program:%d\n",program);
    glAttachShader(program, vertex_shader);
    glAttachShader(program, fragment_shader);

    glBindFragDataLocation(program, 0, "outColor");
    
    glLinkProgram(program);

    


    //get attribute positions
    mvp_location = glGetUniformLocation(program, "MVP");
	printf("mvp_location: %d\n",mvp_location);
    vpos_location = glGetAttribLocation(program, "vPos");
	printf("vpos_location:%d\n",vpos_location);
    vcol_location = glGetAttribLocation(program, "vCol");
	printf("vcol_location:%d\n",vcol_location);
    
    glEnableVertexAttribArray(vpos_location);

    glVertexAttribPointer(vpos_location, 2, GL_FLOAT, GL_FALSE,
                          sizeof(vertices[0]), (void*) 0);

    GLuint id;
    glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &id);
    printf("%d,%d,%d\n",vpos_location,id,vertex_buffer);
    GLenum err = glGetError();


    glEnableVertexAttribArray(vcol_location);
    glVertexAttribPointer(vcol_location, 3, GL_FLOAT, GL_FALSE,
                          sizeof(vertices[0]), (void*) (sizeof(float) * 2));
    err = glGetError();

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

	while (!isCloseRequested())
	{
		glClearColor(0,0,0,1);
		glClear(GL_COLOR_BUFFER_BIT);

        mat4x4 m, p, mvp;

		float ratio = getRatio();
 
        mat4x4_identity(m);
        mat4x4_rotate_Z(m, m, (float) glfwGetTime());
        mat4x4_ortho(p, -ratio, ratio, -1.f, 1.f, 1.f, -1.f);
        mat4x4_mul(mvp, p, m);
 
        glUseProgram(program);
        glUniformMatrix4fv(mvp_location, 1, GL_FALSE, (const GLfloat*) mvp);
        glDrawArrays(GL_TRIANGLES, 0, 3);

		updateDisplay();
	}
	closeDisplay();
}
