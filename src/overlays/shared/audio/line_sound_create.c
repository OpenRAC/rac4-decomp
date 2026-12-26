#include "overlay_asset_entry.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *line_sound_alloc(void);
extern void func_L01_00627610(u8 *p, s32 i, s32 v);
extern u32 line_sound_create(s32, s32 *);

/* from rac3-decomp's func_L04_004BB1A0, constants adapted */
u32 line_sound_create(s32 n, s32 *list) {
    u8 *p;
    s32 i;
    u32 r;
    if (n & 1) {
        r = -1;
    } else {
        p = line_sound_alloc();
        if (p != 0 && n > 0) {
            i = 0;
            do {
                i += 2;
                func_L01_00627610(p, list[0], list[1]);
                list += 2;
            } while (i < n);
        }
        r = -1;
        if (p != 0) {
            r = *(u16 *)(p + 0) | ((u32)(p - (u8 *)line_sound_slots) / 80 << 16);
        }
    }
    return r;
}
