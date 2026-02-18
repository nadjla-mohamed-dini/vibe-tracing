#include "png_writer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/* Simple PNG writer without external dependencies.
 * - PNG: signature + IHDR + IDAT + IEND
 * - IDAT: zlib stream containing DEFLATE stored blocks (no compression)
 * - CRC32 and Adler32 implemented locally
 */

/* ---- CRC32 (table) ---- */
static uint32_t crc_table[256];
static int crc_table_inited = 0;

static void make_crc_table(void) {
    for (uint32_t i = 0; i < 256; ++i) {
        uint32_t c = i;
        for (int j = 0; j < 8; ++j) {
            if (c & 1) c = 0xEDB88320uL ^ (c >> 1);
            else c = c >> 1;
        }
        crc_table[i] = c;
    }
    crc_table_inited = 1;
}

static uint32_t crc32(const uint8_t *buf, size_t len) {
    if (!crc_table_inited) make_crc_table();
    uint32_t c = 0xFFFFFFFFu;
    for (size_t i = 0; i < len; ++i) {
        c = crc_table[(c ^ buf[i]) & 0xFF] ^ (c >> 8);
    }
    return c ^ 0xFFFFFFFFu;
}

/* ---- Adler-32 ---- */
static uint32_t adler32(const uint8_t *data, size_t len) {
    uint32_t a = 1, b = 0;
    const uint32_t MOD_ADLER = 65521;
    for (size_t i = 0; i < len; ++i) {
        a += data[i];
        if (a >= MOD_ADLER) a -= MOD_ADLER;
        b += a;
        if (b >= MOD_ADLER) b -= MOD_ADLER;
    }
    return (b << 16) | a;
}

/* Write 4-byte big-endian integer */
static void write_be32(FILE *f, uint32_t v) {
    uint8_t b[4];
    b[0] = (v >> 24) & 0xFF;
    b[1] = (v >> 16) & 0xFF;
    b[2] = (v >> 8) & 0xFF;
    b[3] = v & 0xFF;
    fwrite(b, 1, 4, f);
}

/* Write PNG chunk: length(4BE) type(4) data CRC(4BE) */
static int write_chunk(FILE *f, const char type[4], const uint8_t *data, uint32_t len) {
    write_be32(f, len);
    uint8_t hdr[4] = { (uint8_t)type[0], (uint8_t)type[1], (uint8_t)type[2], (uint8_t)type[3] };
    fwrite(hdr, 1, 4, f);
    if (len > 0 && data) fwrite(data, 1, len, f);

    /* CRC over type+data */
    uint32_t crc;
    uint8_t *buf = NULL;
    size_t total = 4 + len;
    buf = (uint8_t*)malloc(total);
    if (!buf) return -1;
    memcpy(buf, hdr, 4);
    if (len > 0) memcpy(buf + 4, data, len);
    crc = crc32(buf, total);
    free(buf);
    write_be32(f, crc);
    return 0;
}

/* Build the uncompressed image data: each scanline starts with filter byte 0 */
static uint8_t* build_image_data(const uint8_t *rgb, int width, int height, size_t *out_len) {
    /* Each row: 1 filter byte + 3*width bytes */
    size_t row_bytes = 1 + 3 * (size_t)width;
    size_t total = row_bytes * (size_t)height;
    uint8_t *buf = (uint8_t*)malloc(total);
    if (!buf) return NULL;
    for (int y = 0; y < height; ++y) {
        size_t row_off = (size_t)y * row_bytes;
        buf[row_off] = 0; /* no filter */
        /* PNG rows are top-to-bottom; our buffer is row-major top-to-bottom as render produced */
        size_t src_row = (size_t)y * (size_t)width * 3;
        memcpy(buf + row_off + 1, rgb + src_row, 3 * (size_t)width);
    }
    if (out_len) *out_len = total;
    return buf;
}

/* Create zlib stream with stored DEFLATE blocks (no compression).
 * Returns pointer to buffer and sets out_len. Caller frees buffer.
 */
static uint8_t* zlib_wrap_stored(const uint8_t *data, size_t data_len, size_t *out_len) {
    /* zlib header: CMF=0x78, FLG=0x01 is valid (checks out modulo 31) */
    const uint8_t zlib_hdr[2] = { 0x78, 0x01 };

    /* We will write stored blocks with headers. Each stored block can carry up to 65535 bytes. */
    size_t max_block = 65535;
    /* Estimate size: header(2) + for each block (1 + 2 + 2) + data + adler32(4) */
    size_t num_blocks = (data_len + max_block - 1) / max_block;
    size_t est = 2 + num_blocks * 5 + data_len + 4;
    uint8_t *out = (uint8_t*)malloc(est);
    if (!out) return NULL;
    size_t pos = 0;
    memcpy(out + pos, zlib_hdr, 2); pos += 2;

    size_t remaining = data_len;
    size_t offset = 0;
    for (size_t b = 0; remaining > 0; ++b) {
        uint16_t block_len = (uint16_t)(remaining > max_block ? max_block : remaining);
        uint8_t bfinal = (remaining <= max_block) ? 1 : 0;
        uint8_t header = (uint8_t)(bfinal | (0 << 1)); /* BTYPE=00 (stored) */
        out[pos++] = header;
        /* stored block uses little-endian LEN, NLEN */
        uint16_t len_le = block_len & 0xFFFF;
        uint16_t nlen_le = (~block_len) & 0xFFFF;
        out[pos++] = (uint8_t)(len_le & 0xFF);
        out[pos++] = (uint8_t)((len_le >> 8) & 0xFF);
        out[pos++] = (uint8_t)(nlen_le & 0xFF);
        out[pos++] = (uint8_t)((nlen_le >> 8) & 0xFF);

        memcpy(out + pos, data + offset, block_len);
        pos += block_len;
        offset += block_len;
        remaining -= block_len;
    }

    /* Adler32 of the uncompressed data (big-endian) */
    uint32_t adl = adler32(data, data_len);
    out[pos++] = (uint8_t)((adl >> 24) & 0xFF);
    out[pos++] = (uint8_t)((adl >> 16) & 0xFF);
    out[pos++] = (uint8_t)((adl >> 8) & 0xFF);
    out[pos++] = (uint8_t)(adl & 0xFF);

    *out_len = pos;
    return out;
}

int png_write(const char *filename, const uint8_t *rgb, int width, int height) {
    if (!filename || !rgb || width <= 0 || height <= 0) return -1;
    FILE *f = fopen(filename, "wb");
    if (!f) return -2;

    /* PNG signature */
    const uint8_t png_sig[8] = {137,80,78,71,13,10,26,10};
    fwrite(png_sig, 1, 8, f);

    /* IHDR */
    uint8_t ihdr[13];
    /* width */ ihdr[0] = (width >> 24) & 0xFF; ihdr[1] = (width >> 16) & 0xFF; ihdr[2] = (width >> 8) & 0xFF; ihdr[3] = width & 0xFF;
    /* height */ ihdr[4] = (height >> 24) & 0xFF; ihdr[5] = (height >> 16) & 0xFF; ihdr[6] = (height >> 8) & 0xFF; ihdr[7] = height & 0xFF;
    ihdr[8] = 8; /* bit depth */
    ihdr[9] = 2; /* color type = truecolor RGB */
    ihdr[10] = 0; /* compression */
    ihdr[11] = 0; /* filter */
    ihdr[12] = 0; /* interlace */
    if (write_chunk(f, "IHDR", ihdr, sizeof(ihdr)) != 0) { fclose(f); return -3; }

    /* Build image data */
    size_t img_len = 0;
    uint8_t *img_data = build_image_data(rgb, width, height, &img_len);
    if (!img_data) { fclose(f); return -4; }

    /* zlib-wrap as stored blocks */
    size_t zlen = 0;
    uint8_t *zdata = zlib_wrap_stored(img_data, img_len, &zlen);
    free(img_data);
    if (!zdata) { fclose(f); return -5; }

    /* IDAT chunk(s): write as single IDAT chunk */
    int rc = write_chunk(f, "IDAT", zdata, (uint32_t)zlen);
    free(zdata);
    if (rc != 0) { fclose(f); return -6; }

    /* IEND */
    if (write_chunk(f, "IEND", NULL, 0) != 0) { fclose(f); return -7; }

    fclose(f);
    return 0;
}
