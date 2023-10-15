#version 330 core
layout (triangles) in;
layout (triangle_strip, max_vertices = 3) out;
in vec3 color[];
out vec3 fColor;
void main() {
    gl_Position = vec4(gl_in[0].gl_Position.x,0.5,0.0,1.0);
    fColor = color[0];
    EmitVertex();
    gl_Position = gl_in[1].gl_Position;
    fColor = color[1];
    EmitVertex();
    gl_Position = gl_in[2].gl_Position;
    fColor = color[2];
    EmitVertex();
    EndPrimitive();
}