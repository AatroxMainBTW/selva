#version 330 core
out vec4 color;
in vec3 my_color;
in vec2 my_texture;
uniform sampler2D image;
void main() {
    vec4 image_col = texture(image, my_texture);
    color = vec4(my_color, 1.0)* image_col;
};