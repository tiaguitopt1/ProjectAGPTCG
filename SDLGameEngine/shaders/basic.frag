#version 330 core

// Texture coordinates from the vertex shader
in vec2 v_texCoord;

// Color used for solid rectangles or texture tinting
uniform vec4 u_color;

// Image texture
uniform sampler2D u_texture;

// Select between solid color and texture rendering
uniform bool u_useTexture;

out vec4 frag_color;

void main()
{
    if (u_useTexture)
    {
        // Sample the image at the given UV coordinates.
        // Multiplication by u_color allows tinting.
        frag_color = texture(u_texture, v_texCoord) * u_color;
    }
    else
    {
        // Existing solid-color rendering.
        frag_color = u_color;
    }
}
