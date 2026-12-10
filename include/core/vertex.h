#ifndef VERTEX_H
#define VERTEX_H

struct Vertex {
  float x, y, z;    /* Position */
  float nx, ny, nz; /* Normal */
  float u, v;       /* Texture coordinates */
};

struct Vertex2D {
    float x, y;
    float u, v;
};

#endif
