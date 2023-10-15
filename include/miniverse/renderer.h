#pragma once

typedef struct
{
    float x, y;
    float r, g, b;
} vertex;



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

static const char* geometry_shader_text = 
"#version 330 core\n"
"layout (triangles) in;\n"
"layout (triangle_strip, max_vertices = 3) out;\n"
"in vec3 color[];\n"
"out vec3 fColor;\n"
"void main() {\n"
"    gl_Position = vec4(gl_in[0].gl_Position.x,0.5,0.0,1.0);\n"
"    fColor = color[0];\n"
"    EmitVertex();\n"
"    gl_Position = gl_in[1].gl_Position;\n"
"    fColor = color[1];\n"
"    EmitVertex();\n"
"    gl_Position = gl_in[2].gl_Position;\n"
"    fColor = color[2];\n"
"    EmitVertex();\n"
"    EndPrimitive();\n"
"}";
 
static const char* fragment_shader_text =
"#version 330\n"
"in vec3 fColor;\n"
"out vec4 outColor;\n"
"void main()\n"
"{\n"
"    outColor = vec4(fColor, 1.0);\n"
"}\n";

GLuint initShader(GLenum shaderType, char* shaderFileName);

void initBuffers();

void initShaders();

void initAttributes();

void prepare();

void render();