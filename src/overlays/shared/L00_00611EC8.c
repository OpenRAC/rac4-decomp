#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *D_00276800[];
extern s32 D_00223120;

extern u8 *func_00490968(s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);
extern s32 func_001633D0(void);
extern u128 func_004FE850(void *, f32, f32, f32);

u8 *func_L00_00611EC8(u8 *pos, u8 kind, u8 b, u8 c, u8 d, u8 e, s32 arg6, f32 fa, f32 fb)
{
    u8 *p = func_00490968(0x3A);
    f32 r;
    f32 t;
    f32 u;
    s32 k;

    if (p != NULL) {
        *(u128 *)(p + 0x10) = *(u128 *)pos;
        p[9] = 0x70;
        pos = p + 0x20;
        p[3] = 0x44;
        p[1] = 0;
        p[2] = D_00276800[0][func_001633D0() & 7];
        *(f32 *)(p + 0xC) = 21000.0f;
        p[8] = func_001633D0();
        pos[0x10] = kind;
        pos[0x12] = c;
        pos[0x13] = d;
        *(s32 *)(pos + 0x18) = arg6;
        *(f32 *)(pos + 0x1C) = fa;
        pos[0x11] = b;
        pos[0x15] = e;
        k = pos[0x10];
        switch (k) {
        case 0:
        case 1:
            *(s16 *)(p + 0xA) = b;
            *(s32 *)(p + 4) = 0xFF808080;
            pos[0x14] = 0;
            break;
        case 2:
            r = func_004725D8(3.0f, 9.0f) * fb * 0.016666668f;
            t = func_00472690();
            u = func_004725D8(1.34390354f, 1.79768908f);
            *(u128 *)(p + 0x20) = func_004FE850(&D_00223120, r, t, u);
            *(f32 *)(p + 0xC) = 42000.0f;
            pos[0x16] = (func_001633D0() & 0x1F) + 16;
            *(s32 *)(p + 4) = (pos[0x16] << 24) | 0x808080;
            *(s16 *)(p + 0xA) = e;
            pos[0x14] = k;
            break;
        }
    }
    return p;
}
