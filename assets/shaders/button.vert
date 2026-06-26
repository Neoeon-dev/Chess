#version 330 core

layout(location = 0) in vec2 aPos;

uniform vec2 position;
uniform vec2 size;
uniform vec2 screenSize;

void main()
{
    vec2 pixelPos = position + aPos * size;

    vec2 ndc;
    ndc.x = 2.0 * pixelPos.x / screenSize.x - 1.0;
    ndc.y = 1.0 - 2.0 * pixelPos.y / screenSize.y;

    gl_Position = vec4(ndc, 0.0, 1.0);
}