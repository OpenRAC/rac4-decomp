#include "common.h"

extern s32 func_00505B20(void);
extern u8 D_30A6F0[];

static inline s32 get_count(u8 *p) {
    return *(s32 *)(p + 0x50);
}

static inline u8 *get_entry(u8 *p, s32 i) {
    if (i < 0) {
        i = *(s32 *)(p + 0x54);
        if (i < 0) {
            return 0;
        }
    }
    return *(u8 **)(p + 0x34) + i * 0x18;
}

// Return the index of the first entry of the current slot's list whose record is not kind 1 and has byte +1 clear, or -1.
s32 func_004BCAE0(void) {
    s32 result;
    u8 *base;
    s32 i;
    u8 *e;

    base = (u8 *)(func_00505B20() * 0x534 + (s32)D_30A6F0);
    result = -1;
    for (i = 0; i < get_count(base + 0x4C8); i++) {
        if (result == -1) {
            e = *(u8 **)(get_entry(base + 0x4C8, i) + 8);
            if (*(s32 *)(e + 8) != 1 && e[1] == 0) {
                result = i;
            }
        }
    }
    return result;
}
