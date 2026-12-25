#include "common.h"
#include "names/game.h"

extern u8 *D_00222358;
extern s32 D_00222354;
s32 D_0021E9FC = 0;

static inline u8 *entry(s32 i) {
    return D_00222358 + i * 0x30;
}

extern void copy_aligned(void *d, const void *s, s32 n);

// Copy a table block to the 16-byte aligned buffer at *arena_pos, turn its five header offsets into pointers
// (zero stays zero), add them to the matching offsets of each 0x30-byte entry, then reserve count * 0xE0 bytes.
void func_L00_005D3C40(u8 *source, s32 *arena_pos) {
    s32 size;
    s32 i;

    *arena_pos = (*arena_pos + 0xF) & ~0xF;
    D_00222358 = (u8 *)*arena_pos;
    size = *(s32 *)source;
    *arena_pos += size;
    copy_aligned(D_00222358, source + 4, size);
    if (*(s32 *)(D_00222358 + 4) != 0) {
        *(s32 *)(D_00222358 + 4) += (s32)D_00222358;
    } else {
        *(s32 *)(D_00222358 + 4) = 0;
    }
    if (*(s32 *)(D_00222358 + 8) != 0) {
        *(s32 *)(D_00222358 + 8) += (s32)D_00222358;
    } else {
        *(s32 *)(D_00222358 + 8) = 0;
    }
    if (*(s32 *)(D_00222358 + 0xC) != 0) {
        *(s32 *)(D_00222358 + 0xC) += (s32)D_00222358;
    } else {
        *(s32 *)(D_00222358 + 0xC) = 0;
    }
    if (*(s32 *)(D_00222358 + 0x10) != 0) {
        *(s32 *)(D_00222358 + 0x10) += (s32)D_00222358;
    } else {
        *(s32 *)(D_00222358 + 0x10) = 0;
    }
    if (*(s32 *)(D_00222358 + 0x14) != 0) {
        *(s32 *)(D_00222358 + 0x14) += (s32)D_00222358;
    } else {
        *(s32 *)(D_00222358 + 0x14) = 0;
    }
    for (i = 0; i < *(s32 *)D_00222358; i++) {
        if (*(s16 *)(entry(i) + 0x30) != 0) {
            *(s32 *)(entry(i) + 0x3C) += *(s32 *)(D_00222358 + 4);
        } else {
            *(s32 *)(entry(i) + 0x3C) = 0;
        }
        if (*(s16 *)(entry(i) + 0x32) != 0) {
            *(s32 *)(entry(i) + 0x40) += *(s32 *)(D_00222358 + 8);
        } else {
            *(s32 *)(entry(i) + 0x40) = 0;
        }
        if (*(s16 *)(entry(i) + 0x34) != 0) {
            *(s32 *)(entry(i) + 0x44) += *(s32 *)(D_00222358 + 0xC);
        } else {
            *(s32 *)(entry(i) + 0x44) = 0;
        }
        if (*(s16 *)(entry(i) + 0x36) != 0) {
            *(s32 *)(entry(i) + 0x48) += *(s32 *)(D_00222358 + 0x10);
        } else {
            *(s32 *)(entry(i) + 0x48) = 0;
        }
        if (*(s16 *)(entry(i) + 0x38) != 0) {
            *(s32 *)(entry(i) + 0x4C) += *(s32 *)(D_00222358 + 0x14);
        } else {
            *(s32 *)(entry(i) + 0x4C) = 0;
        }
    }
    D_00222354 = *arena_pos;
    size = *(s32 *)D_00222358 * 0xE0;
    *arena_pos += size;
    D_0021E9FC = size;
}
