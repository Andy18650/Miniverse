#version 330 core
//GEOMETRY SHADER

uniform mat4 MVP;

layout (points) in;
layout (triangle_strip, max_vertices = 24) out;
// in vec3 color[];
in uint block_vsout[];
out vec3 fColor;
out float depth;
void main() {
//================================front side
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.0,0.0,0.0,0.0));
    depth = gl_Position.w;
    fColor = vec3(0.0,0.0,0.0);
    EmitVertex();
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.25,0.0,0.0,0.0));
    fColor = vec3(1.0,0.0,0.0);
    depth = gl_Position.w;
    EmitVertex();
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.0,0.25,0.0,0.0));
    fColor = vec3(0.0,1.0,0.0);
    depth = gl_Position.w;
    EmitVertex();
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.25,0.25,0.0,0.0));
    fColor = vec3(1.0,1.0,0.0);
    depth = gl_Position.w;
    EmitVertex();
    EndPrimitive();
//================================================left side
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.0,0.0,-0.25,0.0));
    fColor = vec3(0.0,0.0,1.0);
    depth = gl_Position.w;
    EmitVertex();
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.0,0.0,0.0,0.0));
    fColor = vec3(0.0,0.0,0.0);
    depth = gl_Position.w;
    EmitVertex();
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.0,0.25,-0.25,0.0));
    fColor = vec3(0.0,1.0,1.0);
    depth = gl_Position.w;
    EmitVertex();
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.0,0.25,0.0,0.0));
    fColor = vec3(0.0,1.0,0.0);
    depth = gl_Position.w;
    EmitVertex();
    EndPrimitive();
//================================================back side
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.25,0.0,-0.25,0.0));
    fColor = vec3(1.0,0.0,1.0);
    depth = gl_Position.w;
    EmitVertex();
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.0,0.0,-0.25,0.0));
    fColor = vec3(0.0,0.0,1.0);
    depth = gl_Position.w;
    EmitVertex();
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.25,0.25,-0.25,0.0));
    fColor = vec3(1.0,1.0,1.0);
    depth = gl_Position.w;
    EmitVertex();
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.0,0.25,-0.25,0.0));
    fColor = vec3(0.0,1.0,1.0);
    depth = gl_Position.w;
    EmitVertex();
    EndPrimitive();
//================================================right side
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.25,0.0,0.0,0.0));
    fColor = vec3(1.0,0.0,0.0);
    depth = gl_Position.w;
    EmitVertex();
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.25,0.0,-0.25,0.0));
    fColor = vec3(1.0,0.0,1.0);
    depth = gl_Position.w;
    EmitVertex();
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.25,0.25,0.0,0.0));
    fColor = vec3(1.0,1.0,0.0);
    depth = gl_Position.w;
    EmitVertex();
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.25,0.25,-0.25,0.0));
    fColor = vec3(1.0,1.0,1.0);
    depth = gl_Position.w;
    EmitVertex();
    EndPrimitive();
//================================================bottom side
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.0,0.0,0.0,0.0));
    fColor = vec3(0.0,0.0,0.0);
    depth = gl_Position.w;
    EmitVertex();
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.0,0.0,-0.25,0.0));
    fColor = vec3(0.0,0.0,1.0);
    depth = gl_Position.w;
    EmitVertex();
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.25,0.0,0.0,0.0));
    fColor = vec3(1.0,0.0,0.0);
    depth = gl_Position.w;
    EmitVertex();
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.25,0.0,-0.25,0.0));
    fColor = vec3(1.0,0.0,1.0);
    depth = gl_Position.w;
    EmitVertex();
    EndPrimitive();
//================================================ top side
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.0,0.25,0.0,0.0));
    fColor = vec3(0.0,1.0,0.0);
    depth = gl_Position.w;
    EmitVertex();
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.25,0.25,0.0,0.0));
    fColor = vec3(1.0,1.0,0.0);
    depth = gl_Position.w;
    EmitVertex();
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.0,0.25,-0.25,0.0));
    fColor = vec3(0.0,1.0,1.0);
    depth = gl_Position.w;
    EmitVertex();
    gl_Position = MVP*(gl_in[0].gl_Position+vec4(0.25,0.25,-0.25,0.0));
    fColor = vec3(1.0,1.0,1.0);
    depth = gl_Position.w;
    EmitVertex();
    EndPrimitive();
//================================================
}