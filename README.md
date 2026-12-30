# Shadercross build
https://nightly.link/libsdl-org/SDL_shadercross/workflows/main/main

# Shader complilation
```bash
rm assets/shaders/bin -rf
mkdir assets/shaders/bin
./SDL3_shadercross-3.0.0-linux-x64/bin/shadercross assets/shaders/src/foo.vert.hlsl -o assets/shaders/bin/foo.vert.spv
./SDL3_shadercross-3.0.0-linux-x64/bin/shadercross assets/shaders/src/foo.frag.hlsl -o assets/shaders/bin/foo.frag.spv
./SDL3_shadercross-3.0.0-linux-x64/bin/shadercross assets/shaders/src/2d.vert.hlsl -o assets/shaders/bin/2d.vert.spv
./SDL3_shadercross-3.0.0-linux-x64/bin/shadercross assets/shaders/src/2d.frag.hlsl -o assets/shaders/bin/2d.frag.spv
./SDL3_shadercross-3.0.0-linux-x64/bin/shadercross assets/shaders/src/sprite.vert.hlsl -o assets/shaders/bin/sprite.vert.spv
./SDL3_shadercross-3.0.0-linux-x64/bin/shadercross assets/shaders/src/sprite.frag.hlsl -o assets/shaders/bin/sprite.frag.spv
./SDL3_shadercross-3.0.0-linux-x64/bin/shadercross assets/shaders/src/text.vert.hlsl -o assets/shaders/bin/text.vert.spv
./SDL3_shadercross-3.0.0-linux-x64/bin/shadercross assets/shaders/src/text.frag.hlsl -o assets/shaders/bin/text.frag.spv
```

# Building
```bash
cmake -S . -B build

cmake --build build
# OR
bear -- cmake --build build
```

# Tidying
```bash
cmake -B build -DENABLE_CLANG_TIDY=ON
cmake --build build
```
