#ifndef CAMERA_H
#define CAMERA_H

#include "vec3.h"
#include "ray.h"

typedef struct Camera {
    Vec3 origin;
    Vec3 lower_left_corner;
    Vec3 horizontal;
    Vec3 vertical;
} Camera;

/* Initialize a simple pinhole camera.
 * vfov_deg: vertical field of view in degrees
 * aspect: width / height
 */
void camera_init(Camera *cam, Vec3 lookfrom, Vec3 lookat, Vec3 vup, float vfov_deg, float aspect);

/* Get a ray through normalized viewport coordinates u (0..1), v (0..1). */
Ray camera_get_ray(const Camera *cam, float u, float v);

#endif /* CAMERA_H */
