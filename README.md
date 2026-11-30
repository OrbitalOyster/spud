# Shadercross build
https://nightly.link/libsdl-org/SDL_shadercross/workflows/main/main

# Shader complilation
```bash
mkdir assets/shaders/bin
./SDL3_shadercross-3.0.0-linux-x64/bin/shadercross assets/shaders/src/foo.vert.hlsl -o assets/shaders/bin/foo.vert.spv
./SDL3_shadercross-3.0.0-linux-x64/bin/shadercross assets/shaders/src/foo.frag.hlsl -o assets/shaders/bin/foo.frag.spv
```

# Building
```bash
cmake -S . -B build

cmake --build build
# OR
bear -- cmake --build build
```
