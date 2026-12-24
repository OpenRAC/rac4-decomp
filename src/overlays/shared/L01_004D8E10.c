#include "common.h"

typedef struct {
    u8 pad0[0x104];
    s32 f104;
    u8 pad108[0xC];
    s16 f114;
    s16 f116;
    u8 pad118[0xC];
    s32 f124;
} Sub4D8E10;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x8B];
    Sub4D8E10 *fAC;
} Obj4D8E10;

f32 func_L01_004D8E10(Obj4D8E10 *a0) {
    Sub4D8E10 *sub = a0->fAC;

    if (a0->f20 == 5 || a0->f20 == 0 || a0->f20 == 6) {
        return 0.0f;
    }
    if (a0->f20 == 4) {
        return 1.0f;
    }
    if (a0->f20 == 2 || a0->f20 == 3) {
        if (sub->f124 == -1) {
            return (f32)sub->f116 / (f32)(s32)((f32)sub->f104 * 60.0f);
        }
        return (f32)sub->f116 / (f32)(s32)((f32)sub->f124 * 60.0f);
    }
    if (a0->f20 == 1) {
        return 1.0f - (f32)sub->f114 / (f32)(s32)((f32)sub->f104 * 60.0f);
    }
    return 1.0f - (f32)sub->f114 / (f32)(s32)((f32)sub->f104 * 60.0f);
}
