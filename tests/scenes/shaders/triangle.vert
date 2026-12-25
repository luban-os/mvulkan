#version 450
layout(push_constant) uniform Place { vec2 at; vec2 size; } place;
layout(location = 0) out vec3 color;
void main() {
    vec2 corner[3] = vec2[](vec2(0, -0.5), vec2(0.5, 0.5), vec2(-0.5, 0.5));
    vec3 colors[3] = vec3[](vec3(1, 0, 0), vec3(0, 1, 0), vec3(0, 0, 1));
    color = colors[gl_VertexIndex];
    gl_Position = vec4(corner[gl_VertexIndex] * place.size + place.at, 0, 1);
}
