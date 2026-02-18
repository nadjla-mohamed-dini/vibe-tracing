#include "ray.h"

Vec3 ray_at(Ray r, float t) {
    return vec3_add(r.origin, vec3_scale(r.dir, t));
}
