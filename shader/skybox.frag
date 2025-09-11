#version 330 core
in vec3 vDirection;
out vec4 FragColor;

void main() {
    vec3 dir = normalize(vDirection);

    float t = clamp(dir.y * 0.5 + 0.5, 0.0, 1.0);

    vec3 topColor = vec3(0.2, 0.4, 0.9);
    vec3 bottomColor = vec3(0.8, 0.9, 1.0);

    vec3 skyColor = mix(bottomColor, topColor, t);

    FragColor = vec4(skyColor, 1.0);
}
