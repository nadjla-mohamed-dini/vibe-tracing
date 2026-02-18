#include "render.h"
#include <stdlib.h>

static inline uint8_t float_to_u8(float v) {
    if (v < 0.0f) v = 0.0f;
    if (v > 1.0f) v = 1.0f;
    return (uint8_t)(v * 255.999f);
}

uint8_t* render_scene_to_buffer(const Scene *scene, const Camera *cam, int width, int height) {
    if (width <= 0 || height <= 0) return NULL;
    size_t sz = (size_t)width * (size_t)height * 3;
    uint8_t *buf = (uint8_t*)malloc(sz);
    if (!buf) return NULL;
    render_scene_fill_buffer(scene, cam, width, height, buf);
    return buf;
}

void render_scene_fill_buffer(const Scene *scene, const Camera *cam, int width, int height, uint8_t *buffer) {
    if (!buffer) return;
    for (int j = 0; j < height; ++j) {
        /* flip v so image rows go top->bottom */
        float v = 1.0f - ( (j + 0.5f) / (float)height );
        for (int i = 0; i < width; ++i) {
            float u = (i + 0.5f) / (float)width;
            Ray r = camera_get_ray(cam, u, v);
            Vec3 col = shade_ray(scene, r);
            size_t idx = ((size_t)j * (size_t)width + (size_t)i) * 3;
            buffer[idx + 0] = float_to_u8(col.x);
            buffer[idx + 1] = float_to_u8(col.y);
            buffer[idx + 2] = float_to_u8(col.z);
        }
    }
}
