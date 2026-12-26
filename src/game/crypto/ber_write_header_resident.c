/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

/* PAL donor: src/pal/game/crypto/ber_write_header_resident.c at 6f59fa0c. */

extern void mem_copy_checked(void *, const void *, u32);

/* Encodes a tag-length-value header: the tag byte (followed by its extra tag bytes when the low five bits are
 * all set), the length in short or long form (0x81..0x84 then big-endian bytes), then copies the value.
 * Stores the encoded size in *size; with no output buffer only the size is computed. */
s32 ber_write_header_resident(u8 *out, u32 *size, s32 room, u32 tag, u8 *tagBytes, s32 value, u32 len) {
    u32 n = 0;
    s32 lenBytes;

    if ((tag & 0x1F) == 0x1F) {
        for (; tagBytes[n] & 0x80; n++) {
        }
        n++;
    }
    if (len < 0x80) {
        lenBytes = 1;
    } else if (len < 0x100) {
        lenBytes = 2;
    } else if (len <= 0xFFFF) {
        lenBytes = 3;
    } else if (len <= 0xFFFFFF) {
        lenBytes = 4;
    } else {
        lenBytes = 5;
    }
    *size = n + lenBytes + 1;
    if (value != 0) {
        *size += len;
    }
    if (out == NULL) {
        return 0;
    }
    if (room < *size) {
        return 0x802;
    }
    *out++ = tag;
    if ((tag & 0x1F) == 0x1F) {
        mem_copy_checked(out, tagBytes, n);
        out += n;
    }
    if (len < 0x80) {
        *out = len;
    } else if (len < 0x100) {
        *out++ = 0x81;
        *out = len;
    } else if (len <= 0xFFFF) {
        *out++ = 0x82;
        *out++ = len >> 8;
        *out = len;
    } else if (len <= 0xFFFFFF) {
        *out++ = 0x83;
        *out++ = len >> 16;
        *out++ = len >> 8;
        *out = len;
    } else {
        *out++ = 0x84;
        *out++ = len >> 24;
        *out++ = len >> 16;
        *out++ = len >> 8;
        *out = len;
    }
    out++;
    if (value != 0) {
        mem_copy_checked(out, (const void *)value, len);
    }
    return 0;
}
