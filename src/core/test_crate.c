#include "core/mesh.h"
#include <cglm/call/mat4.h>
#include <cglm/types.h>
#include <core/test_crate.h>
#include <core/vertex.h>
#include <stdlib.h>

constexpr Uint32 NUMBER_OF_VERTICES = 24;
constexpr Uint32 NUMBER_OF_INDICES = 36;

struct Vertex vertices[NUMBER_OF_VERTICES] = {
    /* Front (+Z) */
    {-0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f},
    {0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f},
    {0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f},
    {-0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f},
    /* Back (-Z) */
    {0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f},
    {-0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f},
    {-0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f},
    {0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f},
    /* Top (+Y) */
    {-0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f},
    {0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f},
    {0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f},
    {-0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f},
    /* Bottom (-Y) */
    {-0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f},
    {0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f},
    {0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f},
    {-0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f},
    /* Right (+X) */
    {0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f},
    {0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f},
    {0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f},
    /* Left (-X) */
    {-0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {-0.5f, -0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f},
    {-0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f},
    {-0.5f, 0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f},
};

Uint32 indices[NUMBER_OF_INDICES] = {
    0,  1,  2,  0,  2,  3,  /* Front*/
    4,  5,  6,  4,  6,  7,  /* Back */
    8,  9,  10, 8,  10, 11, /* Top */
    12, 13, 14, 12, 14, 15, /* Bottom */
    16, 17, 18, 16, 18, 19, /* Right */
    20, 21, 22, 20, 22, 23  /* Left */
};

struct Mesh *create_test_crate_mesh() {
  struct Mesh *result = calloc(1, sizeof(struct Mesh));
  *result = (struct Mesh){
      .number_of_vertices = NUMBER_OF_VERTICES,
      .vertices = vertices,
      .number_of_indices = NUMBER_OF_INDICES,
      .indices = indices,
  };
  glmc_mat4_identity(result->model);
  return result;
}
