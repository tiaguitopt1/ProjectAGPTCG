#version 330 core

// Local-space position of the centered unit quad.
layout(location = 0) in vec2 a_position;

// Texture coordinates selected from the sprite sheet.
layout(location = 1) in vec2 a_texCoord;

// Matrices supplied by OpenGLRenderer.
uniform mat4 u_projection;
uniform mat4 u_model;

// Pass texture coordinates to the fragment shader.
out vec2 v_texCoord;

void main()
{
    // Transform local sprite coordinates into clip space.
    gl_Position = u_projection * u_model * vec4(a_position, 0.0, 1.0);

    v_texCoord = a_texCoord;
}
