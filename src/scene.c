#include "scene.h"
#include <stdlib.h>

void scene_init_default(Scene *scene) {
    scene->sphere_count = 4;
    scene->spheres = (Sphere*)malloc(sizeof(Sphere) * scene->sphere_count);
    if (!scene->spheres) {
        scene->sphere_count = 0;
        return;
    }

    /* Ground (large sphere) */
    scene->spheres[0].center = vec3(0.0f, -1000.5f, -1.0f);
    scene->spheres[0].radius = 1000.0f;
    scene->spheres[0].color = vec3(0.8f, 0.8f, 0.0f);

    /* Center sphere */
    scene->spheres[1].center = vec3(0.0f, 0.0f, -1.0f);
    scene->spheres[1].radius = 0.5f;
    scene->spheres[1].color = vec3(0.1f, 0.2f, 0.5f);

    /* Left sphere */
    scene->spheres[2].center = vec3(-1.0f, 0.0f, -1.5f);
    scene->spheres[2].radius = 0.5f;
    scene->spheres[2].color = vec3(0.8f, 0.1f, 0.1f);

    /* Right sphere */
    scene->spheres[3].center = vec3(1.0f, 0.0f, -1.0f);
    scene->spheres[3].radius = 0.5f;
    scene->spheres[3].color = vec3(0.1f, 0.8f, 0.1f);

    scene->background = vec3(0.70f, 0.80f, 1.00f);
    scene->light_pos = vec3(5.0f, 5.0f, -2.0f);
    scene->light_color = vec3(1.0f, 1.0f, 1.0f);
    scene->ambient = 0.12f;
}

void scene_free(Scene *scene) {
    if (scene->spheres) free(scene->spheres);
    scene->spheres = NULL;
    scene->sphere_count = 0;
}

bool scene_hit(const Scene *scene, Ray r, float t_min, float t_max, HitRecord *rec) {
    HitRecord temp_rec;
    bool hit_anything = false;
    float closest_so_far = t_max;

    for (int i = 0; i < scene->sphere_count; ++i) {
        if (sphere_intersect(&scene->spheres[i], r, t_min, closest_so_far, &temp_rec)) {
            hit_anything = true;
            closest_so_far = temp_rec.t;
            *rec = temp_rec;
        }
    }
    return hit_anything;
}
