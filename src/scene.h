#ifndef SCENE_H
#define SCENE_H

#include "vec3.h"
#include "sphere.h"

typedef struct Scene {
    Sphere *spheres;
    int sphere_count;
    Vec3 background;
    Vec3 light_pos;
    Vec3 light_color;
    float ambient; /* ambient coefficient 0..1 */
} Scene;

/* Initialize a default scene (allocates spheres). Caller should call scene_free. */
void scene_init_default(Scene *scene);

/* Free resources allocated by scene */
void scene_free(Scene *scene);

/* Check ray against all objects in scene. Returns true if hit and fills rec with nearest hit. */
bool scene_hit(const Scene *scene, Ray r, float t_min, float t_max, HitRecord *rec);

#endif /* SCENE_H */
