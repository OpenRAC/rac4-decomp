#include "common.h"

void func_L00_005DE048(void *, s32, void *);
f32 func_L00_005E6118(f32, f32);
void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);

/* Object handler: advances the sub-object timer and pushes state 1. */
s32 func_L01_003CF898(void *object)
{
    u8 *p;
    f32 f;

    p = (u8 *)(*(u8 **)((u8 *)object + 0xAC));
    if (p == 0) {
        if (*(u8 *)((u8 *)object + 0x20) == 0) {
            *(u8 *)((u8 *)object + 0x20) = *(u8 *)((u8 *)object + 0x20) + 1;
        }
        return 1;
    }
    if (*(u8 *)((u8 *)object + 0x20) != 0) {
        return 0;
    }
    f = func_L00_005E6118(0.01f, 0.14f);
    *(u32 *)(p + 0x18) = 0x7C;
    *(f32 *)(p + 0xC) = f;
    *(s32 *)(p + 0x4) = -1;
    func_L00_005DE048(object, 0, p + 0x30);
    func_L01_00591BD8((u8 *)object, 1, -1);
    return 1;
}
