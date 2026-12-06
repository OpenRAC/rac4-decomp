#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Vars {
    u8 pad0[0x6C];
    u16 x6C;
    u8 pad6E[0xB5];
    u8 x123;
    u8 pad124[0x22C];
    u8 x350;
    u8 pad351[0x187];
    s32 x4D8;
    u8 pad4DC;
    u8 x4DD;
} Vars;

typedef struct Moby {
    u8 pad0[0xAC];
    Vars *xAC;
} Moby;

typedef struct G {
    u8 pad0[0x18];
    s32 x18;
} G;

extern G D_00242440;

extern s32 func_00453CE8(s32 *p);
extern s32 func_0046D258(Moby *m, s32 i, u128 *out);
extern s32 func_00474368(Moby *m, s32 a, s32 b);
extern s32 func_0047C548(s32 a);
extern s32 func_00481900(Moby *m, s32 a, void *fn, s32 b, s32 c, s32 d, f32 f);
extern s32 func_00481A48(Moby *m, s32 mode, s32 tmp);
extern s32 func_004889E0(Moby *m, s32 a, f32 f);
extern s32 func_L00_005A81B0(u128 *v, s32 a, Moby *m, u128 *w, f32 f);
extern void func_L01_00596FA8(void *out, Moby *m, s32 a, f32 f);
extern s32 func_L01_003D76F8(void);

s32 func_L01_003D7540(Moby *m, s32 state) {
    u128 buf[3];
    u128 pos;
    Vars *v;
    s32 i;

    v = m->xAC;
    switch (state) {
    case 0:
        v->x4D8 = 0x53;
        func_004889E0(m, 0x11, 0.0f);
        break;
    case 1:
        if (func_00453CE8(&v->x4D8) != 0) {
            func_00481A48(m, v->x123, 0);
            func_00474368(m, 3, -1);
        }
        func_L01_00596FA8(buf, m, (v->x6C & 0x1000) ? 0x800 : state, (f32)v->x350);
        for (i = 0; i < 4; i++) {
            func_0046D258(m, i, &pos);
            if (func_L00_005A81B0(&pos, 0, m, buf, 0.3f) != 0 && D_00242440.x18 != 0
                && (func_0047C548(D_00242440.x18) & 7) != 0) {
                v->x4DD = 0;
                func_00481900(m, 4, (void *)func_L01_003D76F8, 0, 0, 0, 0.0f);
                break;
            }
        }
        break;
    case 4:
        func_004889E0(m, 0, 1.0f);
        v->x4DD = 0;
        break;
    }
    return 1;
}
