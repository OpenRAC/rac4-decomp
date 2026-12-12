#include "common.h"

#include "vu0.h"

extern u8 *D_00276900[];
extern s32 D_00223220;

extern u8 *func_00491450(s32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F70(void);
extern s32 func_001633D8(void);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);

/* Initialize a particle and choose its lifetime and direction by type. */
u8 *func_L00_00617ED8(u8 *pos, u8 a, u8 kind, s16 count, u8 c, u8 e, s32 arg6, f32 fa, f32 fb)
{
    u8 *p = func_00491450(0x51);
    f32 r;
    f32 t;
    f32 u;
    s32 k;

    if (p != NULL) {
        *(vu0_q *)(p + 0x10) = *(vu0_q *)pos;
        p[9] = 0x70;
        pos = p + 0x20;
        p[3] = 0x44;
        p[1] = 0;
        p[2] = D_00276900[0][func_001633D8() & 7];
        *(f32 *)(p + 0xC) = 21000.0f;
        p[8] = func_001633D8();
        pos[0x12] = kind;
        pos[0x13] = c;
        *(s32 *)(pos + 0x18) = arg6;
        *(f32 *)(pos + 0x1C) = fa;
        pos[0x17] = a;
        *(s16 *)(pos + 0x10) = count;
        pos[0x15] = e;
        k = pos[0x12];
        switch (k) {
        case 0:
            *(s16 *)(p + 0xA) = count;
            *(s32 *)(p + 4) = 0xFF808080;
            pos[0x14] = 0;
            break;
        case 1:
            r = func_00472EB8(3.0f, 9.0f) * fb * 0.0200000014f;
            t = func_00472F70();
            u = func_00472EB8(1.34390354f, 1.79768908f);
            *(vu0_q *)(p + 0x20) = func_004FF8C0(&D_00223220, r, t, u);
            *(f32 *)(p + 0xC) = 42000.0f;
            pos[0x16] = (func_001633D8() & 0x1F) + 16;
            *(s32 *)(p + 4) = (pos[0x16] << 24) | 0x808080;
            *(s16 *)(p + 0xA) = e;
            pos[0x14] = k;
            break;
        }
    }
    return p;
}
