#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "render.h"
#include "png_writer.h"
#include "scene.h"
#include "camera.h"

int main(int argc, char **argv) {
    int width = DEFAULT_WIDTH;
    int height = DEFAULT_HEIGHT;
    const char *out_file = "out.png";

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "-w") == 0 && i + 1 < argc) {
            width = atoi(argv[++i]);
        } else if (strcmp(argv[i], "-h") == 0 && i + 1 < argc) {
            height = atoi(argv[++i]);
        } else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            out_file = argv[++i];
        }
    }

    if (width <= 0) width = DEFAULT_WIDTH;
    if (height <= 0) height = DEFAULT_HEIGHT;

    Scene scene;
    scene_init_default(&scene);

    Camera cam;
    float aspect = (float)width / (float)height;
    camera_init(&cam, vec3(3.0f, 3.0f, 2.0f), vec3(0.0f, 0.0f, -1.0f), vec3(0.0f, 1.0f, 0.0f), 20.0f, aspect);

    uint8_t *buffer = render_scene_to_buffer(&scene, &cam, width, height);
    if (!buffer) {
        fprintf(stderr, "Failed to allocate framebuffer\n");
        scene_free(&scene);
        return 1;
    }

    int rc = png_write(out_file, buffer, width, height);
    if (rc != 0) {
        fprintf(stderr, "Failed to write PNG (code %d)\n", rc);
        free(buffer);
        scene_free(&scene);
        return 1;
    }

    printf("Wrote %s (%dx%d)\n", out_file, width, height);

    free(buffer);
    scene_free(&scene);
    return 0;
}

