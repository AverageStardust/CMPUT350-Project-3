#version 120

uniform float time;
uniform vec2 playerPosition;

void main()
{
    gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
    gl_Position.x += sin(time * 15.0 + gl_Position.x * 0.8 + gl_Position.y * -1.7) * 0.035;
    gl_Position.y += sin(time * 12.0 + gl_Position.x * -2.1 + gl_Position.y * 1.1) * 0.008;

    gl_TexCoord[0] = gl_TextureMatrix[0] * gl_MultiTexCoord0;
    gl_FrontColor = gl_Color;
}
