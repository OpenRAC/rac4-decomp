/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division -ffast-math -mvu0-use-vf0-vf3 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0056EBC0. */
#include "common.h"
#include "vu0.h"

typedef struct { u8 pad0[0x4]; s16 h4; s16 h6; f32 f8; f32 fC; } Q;
typedef struct { u8 pad0[0x58]; f32 f58; } R;
typedef struct { vu0_q v0; u8 pad10[0x60]; u8 *p70; u8 pad74[0x20]; s32 i94; } A;
typedef struct { u8 pad0[0xC0]; vu0_q vC0; } Src;
typedef struct { u8 pad0[0xF0]; Src *pF0; u8 padF4[0xC]; s32 i100; u8 pad104[0x27]; u8 b12B; } F;
typedef struct { u8 pad0[0x80]; vu0_q v80; u8 pad90[0x14]; f32 fA4; u8 padA8[0xF0 - 0xA8]; F b; u8 pad[0x470 - 0xF0 - sizeof(F)]; } E;
extern E D_L00_0022CBE0[];
extern void func_L00_0058E990(s32, s32, f32, f32);

static __inline__ s32 facing_away(A *a, Q *q, E *e, F *g) {
    vu0_q temp[1];
    s32 hit = 0;

    if ((q->h4 != 0 && e->fA4 == 0.0f
         && (temp[0] = vu0_dot_xyz(g->pF0->vC0, a->v0), vec_x(temp[0]) <= -0.3f))
        || (__builtin_fabsf(e->fA4) > 0.0001f
            && (temp[0] = vu0_dot_xyz(e->v80, a->v0), vec_x(temp[0]) <= -0.3f))) {
        hit = 1;
    }
    return hit & 0xFF;
}

void func_L00_00590430(u8 *arg, f32 *out1, f32 *out2) {
    A *a = (A *)arg;
    s32 idx = a->i94;
    Q *q = (Q *)(a->p70 + 0x260);
    R *r = (R *)(a->p70 + 0x180);
    E *e = &D_L00_0022CBE0[idx];
    F *g = &D_L00_0022CBE0[idx].b;
    f32 t;

    if (q->h6 == 0 && facing_away(a, q, e, g)) {
        q->h4 = 100;
        t = e->fA4 * 14.2857f;
        t = t < 1.0f ? t : 1.0f;
        {
            f32 top = g->b12B == 1 ? 4.0f : q->fC;
            f32 v = r->f58 + (top - r->f58) * t;
            if (q->f8 < v) q->f8 = v;
        }
        func_L00_0058E990(a->i94, 0, q->f8, 0.003f);
        *out1 = t * 0.02f + 0.02f;
        *out2 = t * 0.100000009f + 0.2f;
    } else {
        if (q->h4 != 0) {
            q->h4 = 0;
            q->f8 = r->f58;
        }
        if (g->i100 == 0x86) {
            *out1 = 0.04f;
            *out2 = 0.2f;
        } else {
            *out1 = 0.02f;
            *out2 = 0.2f;
        }
    }
}
