#version 330 core
layout(location = 0) in vec2 aPos;
out vec3 vDirection;

uniform mat4 invProjection;
uniform mat4 invView;

void main() {
    gl_Position = vec4(aPos, 0.0, 1.0);

    vec4 clipPos = vec4(aPos, 1.0, 1.0);

    vec4 viewPos = invProjection * clipPos;
    viewPos /= viewPos.w;
    vec4 worldDir = invView * vec4(viewPos.xyz, 0.0);

    vDirection = normalize(worldDir.xyz);
}
