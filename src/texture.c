#include <stdio.h>
#include <GLFW/glfw3.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "texture.h"

unsigned int load_texture(const char *path)
{
    // Textures
    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned int texture = 0;

    stbi_set_flip_vertically_on_load(1);
    // gie me a texture
    /*
        "../assets/sample_image.png"	you run from build/, so ../ goes up one folder first
        &width, &height	it fills them for you, that's why there's a &
        &channels	how many numbers per pixel the file has
        4	"always give me 4": red, green, blue, opacity
        unsigned char *	each number is one byte, from 0 to 255
    */
    unsigned char *pixels = stbi_load(path, &width, &height, &channels, 4);
    if (pixels == NULL)
    {
        fprintf(stderr, "Something went wrong when loading a texture\n");
        return 0;
    }
    printf("Width: %d\n Height: %d\n", width, height);
    glGenTextures(1, &texture);
    // Where im working on "It means "from now on, when I say the texture, I mean this one"."
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    stbi_image_free(pixels);

    return texture;
}