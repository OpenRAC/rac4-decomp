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

extern G D_00242340;

extern s32 func_004534D0(s32 *p);
extern s32 func_0046C978(Moby *m, s32 i, u128 *out);
extern s32 func_00473A88(Moby *m, s32 a, s32 b);
extern s32 func_0047BC10(s32 a);
extern s32 func_00480FB8(Moby *m, s32 a, void *fn, s32 b, s32 c, s32 d, f32 f);
extern s32 func_00481100(Moby *m, s32 mode, s32 tmp);
extern s32 func_004889E0(Moby *m, s32 a, f32 f);
extern s32 func_L00_005A7230(u128 *v, s32 a, Moby *m, u128 *w, f32 f);
extern void func_L01_00592CD0(void *out, Moby *m, s32 a, f32 f);
extern s32 func_L01_003D7250(void);

s32 func_L01_003D7098(Moby *m, s32 state) {
    u128 buf[3];
    u128 pos;
    Vars *v;
    s32 i;

    v = m->xAC;
    switch (state) {
    case 0:
        v->x4D8 = 0x64;
        func_004889E0(m, 0x14, 0.0f);
        break;
    case 1:
        if (func_004534D0(&v->x4D8) != 0) {
            func_00481100(m, v->x123, 0);
            func_00473A88(m, 3, -1);
        }
        func_L01_00592CD0(buf, m, (v->x6C & 0x1000) ? 0x800 : state, (f32)v->x350);
        for (i = 0; i < 4; i++) {
            func_0046C978(m, i, &pos);
            if (func_L00_005A7230(&pos, 0, m, buf, 0.3f) != 0 && D_00242340.x18 != 0
                && (func_0047BC10(D_00242340.x18) & 7) != 0) {
                v->x4DD = 0;
                func_00480FB8(m, 4, (void *)func_L01_003D7250, 0, 0, 0, 0.0f);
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
