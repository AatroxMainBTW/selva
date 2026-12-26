#version 33O core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 corner_color;// under the location = 0 line
layout (location = 2) in vec2 texture_s;
uniform mat3 rotation_x;
uniform mat3 rotation_y;
out vec3 my_color;
out vec2 my_texture;
uniform float eye_z;
uniform float eye_x;
uniform mat3 look_y;
uniform mat3 look_x;
uniform vec3 place;
void main() {
    vec3 turned = rotation_y * rotation_x * position + place;                // turn the cube
    vec3 seen = look_x * look_y * (turned - vec3(eye_x, 0.0, eye_z));        // compared to me
    float distance = -seen.z;\                                              // how far
    gl_Position = vec4(seen.x * 2.0, seen.y * 2.0, distance - 0.2, distance); // on the screen
    my_color = corner_color;
    my_texture = texture_s;
};