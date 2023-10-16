#version 330 core
//GEOMETRY SHADER

layout (points) in;
layout (triangle_strip, max_vertices = 4) out;
// in vec3 color[];
in uint block_vsout[];
out vec3 fColor;
void main() {
    gl_Position = gl_in[0].gl_Position+vec4(0.0,0.0,0.0,0.0);
    fColor = vec3(1.0,1.0,1.0);
    EmitVertex();
    gl_Position = gl_in[0].gl_Position+vec4(0.25,0.0,0.0,0.0);
    fColor = vec3(1.0,0.0,0.0);
    EmitVertex();
    gl_Position = gl_in[0].gl_Position+vec4(0.0,0.25,0.0,0.0);
    fColor = vec3(0.0,1.0,0.0);
    EmitVertex();
    gl_Position = gl_in[0].gl_Position+vec4(0.25,0.25,0.0,0.0);
    fColor = vec3(0.0,0.0,1.0);
    EmitVertex();
    EndPrimitive();
}