#include "common.h"
#include "names/level_00.h"

extern u32 crc32_table[];
extern u8 D_1738A0[];

static inline void crc32_words(s32 *crc_ptr, u32 *p, u32 *end)
{
    s32 c;

    c = *crc_ptr;
    for (; p < end; p++) {
        c ^= *p;
        c = ((u32)c >> 8) ^ crc32_table[c & 0xFF];
        c = ((u32)c >> 8) ^ crc32_table[c & 0xFF];
        c = ((u32)c >> 8) ^ crc32_table[c & 0xFF];
        c = ((u32)c >> 8) ^ crc32_table[c & 0xFF];
    }
    *crc_ptr = c;
}

/* Computes a 16-byte-aligned CRC32 checksum over the 0x178-byte block at D_1738A0. */
s32 func_L00_006FEDE8(void)
{
    s32 crc;
    s32 start;
    s32 end;
    s32 misalignment;
    s32 tmp;

    crc = -1;
    start = (s32)D_1738A0;
    end = start + 0x178;
    misalignment = start % 16;
    if (misalignment != 0) {
        tmp = start + 16;
        start = tmp - misalignment;
    }
    misalignment = end % 16;
    if (misalignment != 0) {
        end -= misalignment;
    }
    crc32_words(&crc, (u32 *)start, (u32 *)end);
    return crc;
}
