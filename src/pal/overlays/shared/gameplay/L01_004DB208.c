/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/pal/game.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    s32 x0[4];
    s32 x10[4];
    s32 x20[4];
    u8 pad30[0x38 - 0x30];
    u8 x38;
    u8 pad39;
    s16 x3A;
    f32 x3C;
    s32 x40;
} Vars;

typedef struct {
    u8 pad0[0x10];
    u8 x10[0x10];
    u8 x20;
    u8 pad21[0xAC - 0x21];
    Vars *xAC;
} Moby;

extern s32 D_0021DE3C;

extern void func_L01_004DBA20(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern f32 func_L01_004DB850(Moby *);
extern void func_004E29B8(Moby *, s32);
extern s32 func_L01_0062B6C0(s32, Moby *);
extern s32 func_L00_005A1078(void);
extern s32 func_004E2F98(s32, s32, Moby *, s32);
extern s32 sound_play_class_at(s32, s32, Moby *, void *, s32);
extern f32 func_00476080(f32 *, f32, f32);
extern void func_L01_004DB640(Moby *, s32, f32);
extern void func_L01_004DB470(Moby *, s32);

static inline f32 divh(f32 a, f32 b)
{
    return MAX(a / b, 0.0003f);
}

void func_L01_004DB208(Moby *m)
{
    Vars *v = m->xAC;
    f32 t;
    f32 d;
    s32 n;
    s32 i;

    switch (m->x20) {
    case 0:
        func_L01_004DBA20(m);
        func_00474368(m, 1, -1);
        break;
    case 1:
        t = func_L01_004DB850(m);
        t = MAX(MIN(t, 1.0f), 0.0f);
        for (i = 0; i < 4; i++) {
            if (v->x0[i] == -1 || v->x10[i] == -1 || v->x20[i] == -1) {
                goto skip;
            }
            if (v->x38 != 0) {
                goto check;
            }
            if (t <= 0.0f) {
                goto check;
            }
            if (1.0f <= t) {
                goto check;
            }
            goto skip;
        check:
            if (t == v->x3C) {
                goto skip;
            }
            if (func_L01_0062B6C0(0, m) == 0) {
                if (func_L00_005A1078() != 0 || D_0021DE3C == 1) {
                    v->x40 = func_004E2F98(0, 0x114, m, 0x1BE5);
                } else {
                    v->x40 = sound_play_class_at(0, 4, m, m->x10, 0x1BE5);
                }
            }
            n = v->x3A;
            if (n > 0) {
                d = (n * 5 + 2) / 6;
            } else {
                d = 150.0f;
            }
            func_00476080(&v->x3C, t, divh(__builtin_fabsf(t - v->x3C), d));
            func_L01_004DB640(m, i, v->x3C);
            func_L01_004DB470(m, i);
            continue;
        skip:
            func_004E29B8(m, 1);
        }
        break;
    }
}
