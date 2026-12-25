#include "common.h"
#include "names/level_01.h"

typedef struct {
    u8 pad0[0xAC];
    u8 *fAC;
    u8 pad1[0x100 - 0xB0];
} Type1;

extern s32 func_L01_004D2B58(u8 *object);
extern s32 func_L01_004D2B68(u8 *object);
extern Type1 *moby_array_short;
extern u8 *D_38F118[];

// Pick this object's value from the per-kind table of its linked entry, or its own field when unlinked.
s32 func_L01_004D3178(u8 *obj) {
    s32 r = -1;

    if (*(s32 *)(obj + 0x33C) >= 0) {
        if (func_L01_004D2B58((u8 *)moby_array_short + (*(s32 *)(obj + 0x33C) << 8)) != 0) {
            r = *(s32 *)((u32)D_38F118[0] + (*(s32 *)(moby_array_short[*(s32 *)(obj + 0x33C)].fAC + 0x1C) << 2) + 0x80);
        } else if (func_L01_004D2B68((u8 *)moby_array_short + (*(s32 *)(obj + 0x33C) << 8)) != 0) {
            r = *(s32 *)((u32)D_38F118[0] + (*(s32 *)(moby_array_short[*(s32 *)(obj + 0x33C)].fAC + 0x2C) << 2) + 0xA0);
        }
    } else {
        r = *(s32 *)(obj + 0x31C);
    }
    return r;
}
