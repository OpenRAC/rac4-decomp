#include "common.h"
#include "names/pal/level_00.h"

extern u32 crc32_table[];
extern u8 D_00173920[];

static inline void crc_words(s32 *crc, u32 *p, u32 *end) {
    s32 c = *crc;

    for (; p < end; p++) {
        c ^= *p;
        c = ((u32)c >> 8) ^ crc32_table[c & 0xFF];
        c = ((u32)c >> 8) ^ crc32_table[c & 0xFF];
        c = ((u32)c >> 8) ^ crc32_table[c & 0xFF];
        c = ((u32)c >> 8) ^ crc32_table[c & 0xFF];
    }
    *crc = c;
}

s32 func_L00_00702B60(void) {
    s32 crc = -1;
    s32 start = (s32)D_00173920;
    s32 end = start + 0x178;
    s32 r;

    r = start % 16;
    if (r != 0) {
        start -= r - 16;
    }
    r = end % 16;
    if (r != 0) {
        end = end - r;
    }
    crc_words(&crc, (u32 *)start, (u32 *)end);
    return crc;
}
