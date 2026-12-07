#include <cglm/call/mat4.h>
#include <cglm/types.h>
#include <core/test_crate.h>
#include <core/vertex.h>
#include <stdlib.h>

constexpr Uint32 NUMBER_OF_VERTICES = 12;
constexpr Uint32 NUMBER_OF_INDICES = 36;

struct Vertex vertices[NUMBER_OF_VERTICES] = {
    /* Front side */
    {/* xyz */ -0.5f, 0.5f, 0.5f, /* uv */ 0.0f, 0.0f},
    {/* xyz */ 0.5f, 0.5f, 0.5f, /* uv */ 1.0f, 0.0f},
    {/* xyz */ 0.5f, -0.5f, 0.5f, /* uv */ 1.0f, 1.0f},
    {/* xyz */ -0.5f, -0.5f, 0.5f, /* uv */ 0.0f, 1.0f},
    /* Back side */
    {/* xyz */ -0.5f, 0.5f, -0.5f, /* uv */ 1.0f, 0.0f},
    {/* xyz */ 0.5f, 0.5f, -0.5f, /* uv */ 2.0f, 0.0f},
    {/* xyz */ 0.5f, -0.5f, -0.5f, /* uv */ 2.0f, 1.0f},
    {/* xyz */ -0.5f, -0.5f, -0.5f, /* uv */ 1.0f, 1.0f},
    /* Duplicates for proper textures */
    {/* xyz */ -0.5f, 0.5f, -0.5f, /* uv */ 0.0f, 1.0f},  /* 8 */
    {/* xyz */ 0.5f, 0.5f, -0.5f, /* uv */ 1.0f, 1.0f},   /* 9 */
    {/* xyz */ 0.5f, -0.5f, -0.5f, /* uv */ 1.0f, 0.0f},  /* 10 */
    {/* xyz */ -0.5f, -0.5f, -0.5f, /* uv */ 0.0f, 0.0f}, /* 11 */
};

Uint32 indices[NUMBER_OF_INDICES] = {
    0, 2, 1, 0, 3, 2, 1, 6, 5, 1, 2, 6, 5, 7,  4, 5, 6,  7,
    4, 3, 0, 4, 7, 3, 8, 1, 9, 8, 0, 1, 3, 10, 2, 3, 11, 10,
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
