/* cflags: -ffast-math */
#include "common.h"

extern void func_L00_005E0CE0(void *a, s32 b, s32 c, s32 d, f32 e);
extern s32 func_L00_005E60D0(s32, s32);
extern s32 func_L00_005F8E68(u8 *p);
typedef int u128 __attribute__((mode(TI)));

// Copies state into the linked object, fades its alpha and grows a scale factor.
void func_L01_00456BC0(u8 *obj) {
    u8 *s0;
    u8 *l;
    u8 *table;
    s32 v, random;
    f32 f;

    s0 = *(u8 **)(obj + 0xAC);
    l = *(u8 **)(s0 + 0x290);
    if (l != 0) {
        *(u128 *)(l + 0x10) = *(u128 *)(obj + 0x10);
        l = *(u8 **)(s0 + 0x290);
        *(u128 *)(l + 0xF0) = *(u128 *)(obj + 0xF0);
        table = *(u8 **)(*(u8 **)(s0 + 0x290) + 0x24);
        table += obj[0x54] * 4;
        func_L00_005E0CE0(*(u8 **)(s0 + 0x290),  *(s32 *)(table + 0x48), obj[0x54], 0, *(f32 *)(obj + 0x44));
        random = func_L00_005E60D0(-9, 9);
        v = (s32)((f32)obj[0x23] * 0.3f) + random;
        if (v >= 256)
            v = 255;
        if (v < 0)
            v = 0;
        *(u8 *)(*(u8 **)(s0 + 0x290) + 0x23) = v;
        *(f32 *)(s0 + 0x294) = *(f32 *)(s0 + 0x294) + 0.02f;
        if (func_L00_005F8E68(obj) != 1 && obj[0x20] != 4) {
            f = *(f32 *)(s0 + 0x294);
            f = 1.03f < f ? 1.03f : f;
            *(f32 *)(s0 + 0x294) = f;
        }
        *(f32 *)(*(u8 **)(s0 + 0x290) + 0x70) = *(f32 *)(*(u8 **)(obj + 0x24) + 0x24) * *(f32 *)(s0 + 0x294);
        *(f32 *)(obj + 0x70) = *(f32 *)(*(u8 **)(obj + 0x24) + 0x24) * *(f32 *)(s0 + 0x294);
    }
}
