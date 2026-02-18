#ifndef SPHERE_H
#define SPHERE_H

#include <stdbool.h>
#include "vec3.h"
#include "ray.h"

typedef struct Sphere {
    Vec3 center;
    float radius;
    Vec3 color; /* RGB in [0,1] */
} Sphere;

typedef struct HitRecord {
    float t;
    Vec3 point;
    Vec3 normal; /* outward unit normal */
    Vec3 color;
} HitRecord;

/* Ray-sphere intersection.
 * Returns true if ray hits sphere between t_min and t_max and fills rec.
 */
bool sphere_intersect(const Sphere *s, Ray r, float t_min, float t_max, HitRecord *rec);

#endif /* SPHERE_H */
