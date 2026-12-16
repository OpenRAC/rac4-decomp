#include "common.h"

typedef struct Detector Detector;

s32 func_0014DDC0__pal(s16 mode, u16 period, Detector *state, f32 threshold)
{
    u8 *p = (u8 *)state;
    s32 selected = mode;
    s8 kind = *(s8 *)(p + 0x14);

    if (mode >= 255) {
        selected = 255;
    }
    if (kind == 1) {
        s8 active = *(s8 *)(p + 0x15);
        *(u16 *)(p + 0x10) = 0;
        if (active == 0 && (f32)selected <= threshold) {
            *(s8 *)(p + 0x15) = kind;
        }
    } else {
        f32 product = (f32)period * *(f32 *)(p + 8);
        u32 next = (u32)*(u16 *)(p + 0x10) + 1u;
        s16 count = (s16)next;
        s32 converted;

        *(u16 *)(p + 0x10) = (u16)next;
        converted = (s32)(product + 0.5f);
        if ((s16)converted < count) {
            *(s8 *)(p + 0x15) = 0;
            if (count >= 0x7FBD) {
                *(u16 *)(p + 0x10) = 0x7FBC;
            }
        }
    }
    return *(s8 *)(p + 0x15);
}
