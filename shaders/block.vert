#version 330 core
//VERTEX SHADER
uniform mat4 MVP;
in uint block;
out uint block_vsout;
void main()
{
    // gl_Position = vec4(0.0,0.0,0.0,1.0);
    gl_Position = vec4((block & 0xffu)/4.0,((block >> 16) & 0xffu)/4.0,((block >> 8) & 0xffu)/4.0,1.0);
    block_vsout = block;
}