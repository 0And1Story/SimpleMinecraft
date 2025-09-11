#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec2 aTexCoord;
layout(location = 2) in float faceOffset;

out vec2 TexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform int block_id;
uniform int BLOCK_MAXID;

void main() {
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    TexCoord = vec2((aTexCoord.x + float(block_id)) / float(BLOCK_MAXID), 1.0 - (aTexCoord.y + faceOffset) / 6.0);
}