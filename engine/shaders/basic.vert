#version 330 core

// Vertex position
layout(location = 0) in vec2 a_position;

// Texture coordinates
layout(location = 1) in vec2 a_texCoord;

// Pass texture coordinates to the fragment shader
out vec2 v_texCoord;

void main()
{
    gl_Position = vec4(a_position, 0.0, 1.0);

    v_texCoord = a_texCoord;
}
