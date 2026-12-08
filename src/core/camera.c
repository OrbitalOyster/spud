#include "cglm/call/affine.h"
#include "cglm/call/vec3.h"
#include <cglm/call/cam.h>
#include <cglm/call/mat4.h>
#include <cglm/util.h>
#include <core/camera.h>
#include <stdlib.h>

struct Camera *create_camera() {
  struct Camera *result = calloc(1, sizeof(struct Camera));
  *result = (struct Camera){
      .position = {0.0f, 0.0f, 0.0f},
      .up = {0.0f, 1.0f, 0.0f},
      .direction = {0.0f, 0.0f, -1.0f},
      .fov = 75.0f,
      .near_plane = 0.01f,
      .far_plane = 100.0f,
  };
  return result;
}

void camera_look_at(struct Camera *camera, vec3 target) {
  mat4 view;
  glmc_lookat(camera->position, target, camera->up, view);
  vec3 new_direction = {-view[0][2], -view[1][2], -view[2][2]};
  glmc_vec3_normalize(new_direction);
  glmc_vec3_copy(new_direction, camera->direction);
}

void get_vp(struct Camera *camera, float aspect, mat4 *vp) {
  /* View */
  mat4 view;
  glmc_look(camera->position, camera->direction, camera->up, view);
  /* Projection */
  mat4 projection;
  glmc_mat4_identity(projection);
  glmc_perspective(glm_rad(camera->fov), aspect, camera->near_plane,
                   camera->far_plane, projection);
  /* Result */
  glmc_mul(projection, view, (vec4 *)vp);
}

/* TODO: Probably don't need it */
void get_mvp(struct Camera *camera, float aspect, mat4 model, mat4 *mvp) {
  /* View */
  mat4 view;
  glmc_look(camera->position, camera->direction, camera->up, view);
  /* Projection */
  mat4 projection;
  glmc_mat4_identity(projection);
  glmc_perspective(glm_rad(camera->fov), aspect, camera->near_plane,
                   camera->far_plane, projection);
  /* Model */
  glmc_mul(projection, view, view);
  glmc_mul(view, model, (vec4 *)mvp);
}
