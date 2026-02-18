#include "sphere.h"
#include <math.h>

bool sphere_intersect(const Sphere *s, Ray r, float t_min, float t_max, HitRecord *rec) {
    Vec3 oc = vec3_sub(r.origin, s->center);
    float a = vec3_dot(r.dir, r.dir);
    float half_b = vec3_dot(oc, r.dir);
    float c = vec3_dot(oc, oc) - s->radius * s->radius;
    float discriminant = half_b*half_b - a*c;
    if (discriminant < 0.0f) return false;
    float sqrtd = sqrtf(discriminant);

    /* Find nearest root in acceptable range */
    float root = (-half_b - sqrtd) / a;
    if (root < t_min || root > t_max) {
        root = (-half_b + sqrtd) / a;
        if (root < t_min || root > t_max) return false;
    }

    rec->t = root;
    rec->point = ray_at(r, root);
    rec->normal = vec3_scale(vec3_sub(rec->point, s->center), 1.0f / s->radius);
    rec->normal = vec3_normalize(rec->normal);
    rec->color = s->color;
    return true;
}
