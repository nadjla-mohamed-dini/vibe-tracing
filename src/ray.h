#ifndef RAY_H
#define RAY_H

#include "vec3.h"

typedef struct Ray {
    Vec3 origin;
    Vec3 dir; /* should be normalized for convenience */
} Ray;

/* Compute point along ray: origin + t * dir */
Vec3 ray_at(Ray r, float t);

#endif /* RAY_H */
