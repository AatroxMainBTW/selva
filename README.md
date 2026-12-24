# selva

A small 3D engine written from scratch in C and OpenGL, to learn how 3D graphics really work.

"Selva" is Spanish for jungle: the goal is to walk through one, in the fog, in the style of late 90s games.

## Status

A textured square: an image is loaded from disk, sent to the GPU and drawn with shaders.

## Roadmap

- [x] Open a window
- [x] First triangle
- [x] Shaders and colours
- [x] Textures
- [ ] A cube in 3D
- [ ] First-person camera
- [ ] Load a model from an `.obj` file
- [ ] Ground and fog
- [ ] First dinosaur

## Build (macOS)

    brew install glfw
    cmake -S . -B build
    cmake --build build
    cd build
    ./triangle

Run it from the `build` folder: the image is looked up in `../assets/`.

The image is not in this repository. Put any JPEG at `assets/sample_image.jpeg` before running.

## Libraries

- [GLFW](https://www.glfw.org) for the window
- [stb_image](https://github.com/nothings/stb) to read images (included in `src/`)
