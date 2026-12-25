#version 450
layout(location = 0) in vec3 position;
layout(location = 1) in vec2 uv;
layout(set = 0, binding = 0) uniform View { mat4 turn; } view;
layout(location = 0) out vec2 at;
void main() {
    at = uv;
    gl_Position = view.turn * vec4(position + vec3(0.1 * gl_InstanceIndex, 0, 0.2 * gl_InstanceIndex), 1);
}
