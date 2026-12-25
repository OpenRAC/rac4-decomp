#include "common.h"

extern void func_004697C0(void *, s32, s32);
extern void func_00469800(void);
extern void func_0046DEF8(f32, f32);

/* Loads the two key frames around time frame of a layer's animation and blends them over the current
   pose with an eased weight from u. */
void func_0046EAC8(u8 *anim, f32 frame, f32 weight)
{
    s32 i;
    f32 frac;
    s32 next;
    u8 *base;
    s32 count;
    s32 off;
    u8 *a;
    u8 *b;

    i = (s32)frame;
    frac = frame - (f32)i;
    next = i + 1;
    base = *(u8 **)(anim + 0x1C);
    off = base[1];
    count = base[2];
    if (next == anim[0x10]) {
        next = 0;
    }
    a = base + (off + i * count) * 16;
    b = base + (next * count + off) * 16;
    if (off != 0) {
        func_004697C0(base, off, 0x2000);
        func_00469800();
    }
    if (count != 0) {
        func_004697C0(a, count, 0x3000);
        func_00469800();
        func_004697C0(b, count, 0x3800);
        func_00469800();
    }
    func_0046DEF8(frac, weight * weight * (3.0f - (weight + weight)));
}
