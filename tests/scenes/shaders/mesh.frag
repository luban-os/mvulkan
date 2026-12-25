#version 450
layout(location = 0) in vec2 at;
layout(set = 0, binding = 1) uniform sampler2D image;
layout(constant_id = 0) const float kBright = 1.0;
layout(location = 0) out vec4 pixel;
void main() { pixel = vec4(texture(image, at).rgb * kBright, 1); }
