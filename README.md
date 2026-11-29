# Shader complilation

```bash
./shadercross/bin/shadercross assets/shaders/src/foo.vert.hlsl -o assets/shaders/bin/foo.vert.spv
./shadercross/bin/shadercross assets/shaders/src/foo.frag.hlsl -o assets/shaders/bin/foo.frag.spv
```

# Building

```bash
cmake -S . -B build

cmake --build build
# OR
bear -- cmake --build build
```
