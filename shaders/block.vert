#version 330 core
//VERTEX SHADER
uniform mat4 MVP;
in uint block;
out uint block_vsout;
void main()
{
    // if(block==0u){
    // gl_Position = vec4(1.0486,0.25,-0.0,1.0);
    // // }else if (block == 1065353216u){
    // }else{
    // gl_Position = vec4(block/1000000000f,0.0,0.0,1.0);
    // }
    // gl_Position = vec4(block/4.0f,0,0,1);
    gl_Position = vec4((block & 0xffu)/4.0,((block >> 16) & 0xffu)/4.0,((block >> 8) & 0xffu)/4.0,1.0);
    // block_vsout = (int)block;
    block_vsout=0u;
}