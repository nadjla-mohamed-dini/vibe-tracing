#ifndef SHADE_H
#define SHADE_H

#include "vec3.h"
#include "ray.h"
#include "scene.h"

/* Compute color for a ray in the scene (single bounce, hard shadows).
 * Returns RGB in [0,1].
 */
Vec3 shade_ray(const Scene *scene, Ray r);

#endif /* SHADE_H */
