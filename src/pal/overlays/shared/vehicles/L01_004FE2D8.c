/* cflags: -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/pal/levels.h"

/* A turn about one axis by half the angle given. */
static __inline__ vu0_q spin(s32 axis, f32 angle) {
    s32 vf15;
    return vu0_turn_axis(axis, angle, vf15);
}
typedef struct {
    vu0_q turn;
    u8 pad10[0x30];
} Arm;

typedef struct {
    u8 pad000[0x76];
    s16 f76;
    u8 pad078[0x230 - 0x78];
    f32 f230;
    u8 pad234[0x23C - 0x234];
    f32 f23C;
    u8 pad240[0x2D0 - 0x240];
    Arm arms[2];
    Arm ends[2];
} TurretVars;

extern void func_00453CB8(vu0_q *, vu0_q *, vu0_q *);
extern void gun_turret_aim_and_fire(void *);

static __inline__ vu0_q clear_all(void) {
    vu0_q r;
    __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(r));
    return r;
}

static __inline__ vu0_q neg_w(vu0_q v, vu0_q zero) {
    __asm__("vsub.w %0, %1, %0" : "+j"(v) : "j"(zero));
    return v;
}

static __inline__ void copy(vu0_q *dst, vu0_q src) {
    *dst = src;
}

static __inline__ vu0_q turned(vu0_q q, vu0_q turn) {
    vu0_q a, b, out;
    copy(&a, q);
    copy(&b, turn);
    func_00453CB8(&out, &a, &b);
    return out;
}

static __inline__ f32 smaller(f32 a, f32 b) {
    return a > b ? b : a;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

/* Turns the two sides by half their angle, and swings the two ends apart while their spin lasts. */
void func_L01_004FE2D8(void *moby, TurretVars *vars, s32 buttons) {
    s32 i;

    for (i = 0; i < 2; i++) {
        ((TurretVars *)((u8 *)vars + i * 0x40))->arms[0].turn = spin(1, vars->f230);
    }
    if (buttons & 0x28) {
        vars->f23C = smaller(vars->f23C + 0.0139626348f, 0.261799425f);
    } else if (vars->f23C > 0.0f) {
        vars->f23C = larger(vars->f23C - 0.00575958658f, 0.0f);
    }
    if (vars->f23C > 0.0f) {
        vu0_q turn = spin(0, vars->f23C);
        for (i = 0; i < 2; i++) {
            TurretVars *side = (TurretVars *)((u8 *)vars + i * 0x40);
            side->ends[0].turn = turned(side->ends[0].turn, turn);
            turn = neg_w(turn, clear_all());
        }
        if (vars->f76 == 0) {
            gun_turret_aim_and_fire(moby);
        }
    }
}
