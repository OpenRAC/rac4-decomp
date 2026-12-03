#include "common.h"

extern f32 func_0049B528(void *value, s32 target);
extern void func_0049C988(s32 a, s32 b);
extern s32 func_00505B20(void);
extern u8 D_306FFC[];
extern u8 D_3071A8[];

void func_0049C808(void) {
    s32 i;
    s32 slot;
    u8 *base;
    s32 table;
    u8 *p;
    s32 active;
    s32 hit;
    s32 shared;

    i = 0;
    shared = 4;
    slot = func_00505B20();
    table = (s32)D_306FFC;
    base = D_3071A8 + (slot << 9);
    do {
        if (slot == shared) {
            p = (u8 *)(i * 0x3C + table);
        } else {
            p = base + i * 0x3C;
        }
        if (*(f32 *)(p + 0x38) != 0.0f || *(u8 *)(p + 0x34) != 0) {
            hit = (func_0049B528(p, 1) != 0.0f);
            active = hit;
            hit = (func_0049B528(p + 0x38, *(u8 *)(p + 0x34)) != 0.0f);
            hit = hit | active;
            active = hit != 0;
            hit = (func_0049B528(p + 0x28, *(u8 *)(p + 0x24)) != 0.0f);
            hit = hit | active;
            active = hit != 0;
            hit = (func_0049B528(p + 0x30, *(u8 *)(p + 0x2C)) != 0.0f);
            if (hit | active) {
                func_0049C988(slot, i);
            }
        }
        i++;
    } while (i < 2);
}
