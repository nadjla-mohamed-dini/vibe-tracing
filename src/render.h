#ifndef RENDER_H
#define RENDER_H

#include <stdint.h>
#include "camera.h"
#include "scene.h"
#include "shade.h"

#define DEFAULT_WIDTH 800
#define DEFAULT_HEIGHT 600

/* Allocate and render the scene into an RGB buffer (width*height*3).
 * Caller must free the returned pointer.
 */
uint8_t* render_scene_to_buffer(const Scene *scene, const Camera *cam, int width, int height);

/* Render into an existing buffer (size must be width*height*3). */
void render_scene_fill_buffer(const Scene *scene, const Camera *cam, int width, int height, uint8_t *buffer);

#endif /* RENDER_H */
