# selva

A small 3D engine written from scratch in C and OpenGL, to learn how 3D graphics really work.

"Selva" is Spanish for jungle: the goal is to walk through one, in the fog, in the style of late 90s games.

## Status

Just started: opening a window.

## Roadmap

- [ ] Open a window
- [ ] First triangle
- [ ] Shaders and colours
- [ ] Textures
- [ ] A cube in 3D
- [ ] First-person camera
- [ ] Load a model from an `.obj` file
- [ ] Ground and fog
- [ ] First dinosaur

## Build (macOS)

    brew install glfw
    cmake -S . -B build
    cmake --build build
    ./build/selva
