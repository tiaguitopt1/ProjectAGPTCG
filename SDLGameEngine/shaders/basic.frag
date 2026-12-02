#version 330 core

in vec2 v_texCoord;

uniform vec4 u_color;
uniform sampler2D u_texture;
uniform bool u_useTexture;

out vec4 frag_color;

void main()
{
    if (u_useTexture)
    {
        // u_color can be used to tint the texture.
        frag_color = texture(u_texture, v_texCoord) * u_color;
    }
    else
    {
        frag_color = u_color;
    }
}