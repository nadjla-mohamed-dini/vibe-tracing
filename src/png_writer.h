#ifndef PNG_WRITER_H
#define PNG_WRITER_H

#include <stdint.h>

/* Write an RGB image buffer (width*height*3, row-major) to a PNG file.
 * Returns 0 on success, non-zero on error.
 */
int png_write(const char *filename, const uint8_t *rgb, int width, int height);

#endif /* PNG_WRITER_H */
