#include "shade.h"
#include <math.h>

/* Small epsilon to avoid self-intersections */
#define EPSILON 1e-4f

static float clamp01(float v) {
    if (v < 0.0f) return 0.0f;
    if (v > 1.0f) return 1.0f;
    return v;
}

Vec3 shade_ray(const Scene *scene, Ray r) {
    HitRecord rec;
    if (!scene_hit(scene, r, 0.001f, 1e30f, &rec)) {
        return scene->background;
    }

    /* Direction to light and distance */
    Vec3 to_light = vec3_sub(scene->light_pos, rec.point);
    float dist_to_light = vec3_length(to_light);
    Vec3 light_dir = vec3_normalize(to_light);

    /* Shadow test: cast a ray towards the light */
    Vec3 shadow_origin = vec3_add(rec.point, vec3_scale(rec.normal, EPSILON));
    Ray shadow_ray; shadow_ray.origin = shadow_origin; shadow_ray.dir = light_dir;
    HitRecord tmp;
    bool in_shadow = scene_hit(scene, shadow_ray, 0.001f, dist_to_light - EPSILON, &tmp);

    /* Lambertian diffuse */
    float ndotl = vec3_dot(rec.normal, light_dir);
    if (ndotl < 0.0f) ndotl = 0.0f;

    Vec3 ambient_col = vec3_scale(rec.color, scene->ambient);

    Vec3 diffuse_col = vec3(0,0,0);
    if (!in_shadow) {
        float diff = ndotl; /* simple lambert */
        diffuse_col = vec3_scale(vec3_mul(rec.color, scene->light_color), diff);
    }

    Vec3 col = vec3_add(ambient_col, diffuse_col);
    /* clamp each component */
    col.x = clamp01(col.x);
    col.y = clamp01(col.y);
    col.z = clamp01(col.z);
    return col;
}
