#version 330 core

uniform bool useTexture;

uniform vec4 myColor;
uniform sampler2D pieceTexture;

in vec2 TexCoord;

out vec4 FragColor;

void main()
{
    if(useTexture)
    {
        FragColor =
            texture(
                pieceTexture,
                TexCoord
            );
    }
    else
    {
        FragColor = myColor;
    }
}