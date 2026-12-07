#include "common.h"

extern u8 *D_00222458;
extern s32 D_00222454__pal;
s32 D_0021EA7C = 0;

static inline u8 *entry(s32 i) {
    return D_00222458 + i * 0x30;
}

extern void func_00453F30(void *d, const void *s, s32 n);

// Copy a table block to the 16-byte aligned buffer at *pos, turn its five header offsets into pointers
// (zero stays zero), add them to the matching offsets of each 0x30-byte entry, then reserve count * 0xE0 bytes.
void func_L00_005D62E8(u8 *src, s32 *pos) {
    s32 n;
    s32 i;

    *pos = (*pos + 0xF) & ~0xF;
    D_00222458 = (u8 *)*pos;
    n = *(s32 *)src;
    *pos += n;
    func_00453F30(D_00222458, src + 4, n);
    if (*(s32 *)(D_00222458 + 4) != 0) {
        *(s32 *)(D_00222458 + 4) += (s32)D_00222458;
    } else {
        *(s32 *)(D_00222458 + 4) = 0;
    }
    if (*(s32 *)(D_00222458 + 8) != 0) {
        *(s32 *)(D_00222458 + 8) += (s32)D_00222458;
    } else {
        *(s32 *)(D_00222458 + 8) = 0;
    }
    if (*(s32 *)(D_00222458 + 0xC) != 0) {
        *(s32 *)(D_00222458 + 0xC) += (s32)D_00222458;
    } else {
        *(s32 *)(D_00222458 + 0xC) = 0;
    }
    if (*(s32 *)(D_00222458 + 0x10) != 0) {
        *(s32 *)(D_00222458 + 0x10) += (s32)D_00222458;
    } else {
        *(s32 *)(D_00222458 + 0x10) = 0;
    }
    if (*(s32 *)(D_00222458 + 0x14) != 0) {
        *(s32 *)(D_00222458 + 0x14) += (s32)D_00222458;
    } else {
        *(s32 *)(D_00222458 + 0x14) = 0;
    }
    for (i = 0; i < *(s32 *)D_00222458; i++) {
        if (*(s16 *)(entry(i) + 0x30) != 0) {
            *(s32 *)(entry(i) + 0x3C) += *(s32 *)(D_00222458 + 4);
        } else {
            *(s32 *)(entry(i) + 0x3C) = 0;
        }
        if (*(s16 *)(entry(i) + 0x32) != 0) {
            *(s32 *)(entry(i) + 0x40) += *(s32 *)(D_00222458 + 8);
        } else {
            *(s32 *)(entry(i) + 0x40) = 0;
        }
        if (*(s16 *)(entry(i) + 0x34) != 0) {
            *(s32 *)(entry(i) + 0x44) += *(s32 *)(D_00222458 + 0xC);
        } else {
            *(s32 *)(entry(i) + 0x44) = 0;
        }
        if (*(s16 *)(entry(i) + 0x36) != 0) {
            *(s32 *)(entry(i) + 0x48) += *(s32 *)(D_00222458 + 0x10);
        } else {
            *(s32 *)(entry(i) + 0x48) = 0;
        }
        if (*(s16 *)(entry(i) + 0x38) != 0) {
            *(s32 *)(entry(i) + 0x4C) += *(s32 *)(D_00222458 + 0x14);
        } else {
            *(s32 *)(entry(i) + 0x4C) = 0;
        }
    }
    D_00222454__pal = *pos;
    n = *(s32 *)D_00222458 * 0xE0;
    *pos += n;
    D_0021EA7C = n;
}
