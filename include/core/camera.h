#ifndef CAMERA_H
#define CAMERA_H

#include <cglm/types.h>

struct Camera {
  vec3 position;
  vec3 direction;
  vec3 up;
  float fov;
  float near_plane;
  float far_plane;
};

struct Camera *create_camera();
void camera_look_at(struct Camera *camera, vec3 target);
void get_vp(struct Camera *camera, float aspect, mat4 *vp);
// void get_mvp(struct Camera *camera, float aspect, mat4 model, mat4 *dest);

#endif
