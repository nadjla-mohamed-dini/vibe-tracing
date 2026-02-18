#include "camera.h"
#include <math.h>

static float deg2rad(float deg) { return deg * (3.14159265358979323846f / 180.0f); }

void camera_init(Camera *cam, Vec3 lookfrom, Vec3 lookat, Vec3 vup, float vfov_deg, float aspect) {
    float theta = deg2rad(vfov_deg);
    float half_height = tanf(theta * 0.5f);
    float viewport_height = 2.0f * half_height;
    float viewport_width = aspect * viewport_height;

    Vec3 w = vec3_normalize(vec3_sub(lookfrom, lookat));
    Vec3 u = vec3_normalize(vec3_cross(vup, w));
    Vec3 v = vec3_cross(w, u);

    cam->origin = lookfrom;
    cam->horizontal = vec3_scale(u, viewport_width);
    cam->vertical = vec3_scale(v, viewport_height);
    cam->lower_left_corner = vec3_sub(
        vec3_sub(vec3_sub(cam->origin, vec3_scale(cam->horizontal, 0.5f)), vec3_scale(cam->vertical, 0.5f)), w
    );
}

Ray camera_get_ray(const Camera *cam, float s, float t) {
    Vec3 dir = vec3_sub(vec3_add(vec3_add(cam->lower_left_corner, vec3_scale(cam->horizontal, s)), vec3_scale(cam->vertical, t)), cam->origin);
    Ray r;
    r.origin = cam->origin;
    r.dir = vec3_normalize(dir);
    return r;
}
