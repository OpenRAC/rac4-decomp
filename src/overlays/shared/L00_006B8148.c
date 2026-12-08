#include "common.h"

extern s32 func_L00_005E0B30(void *, s32, s32, s32, f32, s32, s32);
extern s32 D_00220610[2];

// Create and store the selected object handle for this slot.
void func_L00_006B8148(u8 *p, s32 slot, s32 unused2, s32 id, s32 scale) {
    u8 *o;
    u8 *t;
    s32 type;
    s32 initial_type;
    s32 kind;
    s32 flag;
    s32 state;
    s32 value;
    s32 off;
    s32 *entry;
    f32 float_scale;

    o = p;
    initial_type = *(s32 *)(o + 0x2318);
    if (*(s32 *)((u32)o + (slot << 2) + 0x7E0) != 0) {
        goto done;
    }
    if (initial_type == 0xF && slot != 0) {
        goto done;
    }
    state = *(s32 *)(o + 0x25CC);
    flag = 0xA;
    if (state == 0x7D || state == 3) {
        flag = 1;
    }
    t = *(u8 **)(o + 0x2EF0);
    type = *(s32 *)(o + 0x2318);
    kind = (u8)(t[0x54] - 0xC);
    if ((u32)kind <= 6) {
        flag = 1;
    }
    if (type == 0x10) {
        flag = 1;
    }
    if (type == 5) {
        id = 0x42;
        value = *(s32 *)(*(u8 **)(t + 0x24) + 0x150);
    } else if (type == 3) {
        goto common_model;
    } else if (type == 2) {
        id = 0x40;
        value = *(s32 *)(*(u8 **)(t + 0x24) + 0x148);
    } else if (type == 0xF) {
        id = 0x2E;
        value = *(s32 *)(*(u8 **)(t + 0x24) + 0x100);
    } else if (type == 4 || type == 0xA || type == 0xD) {
common_model:
        id = 0x44;
        value = *(s32 *)(*(u8 **)(t + 0x24) + 0x158);
    } else {
        value = *(s32 *)(*(u8 **)(t + 0x24) + 0x180);
    }
    off = slot * 4;
    entry = (s32 *)((u8 *)D_00220610 + off);
    float_scale = (f32)scale;
    value = func_L00_005E0B30(*(u8 **)(o + 0x2EF0), value, id, flag, float_scale, *entry, 0xFF);
    *(s32 *)(o + off + 0x7E0) = value;
    if (slot == 1 || *(s32 *)(o + 0x2318) == 0xF) {
        *(s32 *)(o + 0x7FC) = *(s32 *)(o + 0x2318);
    }
done:
    return;
}
