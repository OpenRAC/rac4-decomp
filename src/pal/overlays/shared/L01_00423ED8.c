/* cflags: -ffast-math @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef int PalEffectQuad __attribute__((mode(TI)));

typedef struct Moby Moby;

typedef struct {
    f32 f0;
    Moby *f4;
    s16 f8;
    u8 padA[2];
    s32 fC;
    vu0_q f10;
} Vars;

struct Moby {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x49];
    u16 f6A;
    u8 pad6C[0x40];
    Vars *fAC;
    u8 padB0[8];
    s32 fB8;
    u8 padBC[2];
    u8 fBE;
    u8 padBF[0x35];
    f32 fF4;
    f32 fF8;
};

typedef struct {
    u8 pad0[0x18];
    Moby *f18;
    u8 pad1C[0x24];
    vu0_q f40;
} Hit;

extern s32 D_L00_00222390[2];
extern f32 D_0022145C[1];
extern s32 D_00223220[2];
extern Hit D_00239840;
extern s32 D_0021DE40;
s32 D_L01_0022122C = 0;

extern s32 func_0041B550(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);
extern void func_L01_00423E58(Moby *, vu0_q, f32, f32);
extern Moby *func_L01_00424900(Moby *);
extern s32 func_004416B0(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_004426C8(vu0_q *, s32, void *, f32);
extern s32 func_00453CE8(s32 *);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern void func_0046C6B0(Moby *);
extern s32 func_004730F8(void *);
extern void func_00474368(Moby *, s32, s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern vu0_q func_004FF948(void *, f32, f32);

/* The square of the distance on the ground from an object to its target; 100 without a target. */
static __inline__ f32 reach(Moby *target, Moby *moby) {
    if (target) {
        vu0_q saved[1];
        vu0_q sum = vu0_sum_xy(vu0_square(vu0_sub_xyz(moby->f10, target->f10)));

        saved[0] = sum;
        return vu0_read_x(sum);
    }
    return 100.0f;
}

/* The length of the part of v on the ground. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* 1 when the shot has fallen too low or has lived too long. */
static __inline__ s32 is_over(Moby *moby, Vars *vars) {
    s32 over = 0;

    moby->f6A++;
    vars->f8--;
    if (vu0_lane_z(moby->f10) < D_0022145C[0] || vars->f8 < -150) {
        over = 1;
    }
    return over;
}

static __inline__ void add2(vu0_q *to, const vu0_q *a, const vu0_q *b) {
    *to = vu0_add_xyz(*a, *b);
}
static __inline__ void fall(vu0_q *v) {
    *v = vu0_add_z(*v, vu0_const_x(0xBC03126F));
}
static __inline__ void bounce2(vu0_q *v, vu0_q normal) {
    f32 d = dot(normal, *v) * 1.9f;
    *v = vu0_sub_xyz(*v, vu0_scale_xyz(normal, vu0_float_x(d)));
}
static __inline__ void set(vu0_q *to, vu0_q v) {
    *to = v;
}
/* 1 the first time it is called in a state. */
static __inline__ s32 first_time(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ void blast(Moby *moby, Moby *burst) {
    if (burst) {
        burst->fB8 = moby->fB8;
    }
}

/* Update of a bouncing shot: it falls, turns with its speed, jumps off what it hits toward the nearest target and
 * bursts near one, on a hit object, or at the end of its time. */
void func_L01_00423ED8(Moby *moby) {
    Vars *vars = moby->fAC;
    vu0_q from;
    vu0_q to;
    vu0_q normal;

    if (moby->f20 != 2) {
        if ((u8)is_over(moby, vars)) {
            func_00474368(moby, 2, -1);
        }
        func_00453CE8(&vars->fC);
    }
    switch (moby->f20) {
        case 0:
            func_00474368(moby, 1, -1);
        case 1: {
            f32 before = reach(vars->f4, moby);
            f32 speed, now;
            s32 kind;
            f32 limit;

            moby->f10 = vu0_sub_z(moby->f10, vu0_const_x(0x3E4CCCCD));
            from = moby->f10;
            add2(&to, &from, &vars->f10);
            fall(&vars->f10);
            speed = length_xy(vars->f10);
            limit = 0.20000002f;
            speed = speed > limit ? limit : speed;
            speed = speed > 0.0f ? speed : 0.0f;
            kind = 0;
            moby->fF8 = func_00454208(vec_x(vars->f10), vec_y(vars->f10));
            moby->fF4 = func_00454328(moby->fF4, speed * 0.25132743f / limit);
            if (moby->f6A <= 24) {
                kind |= 2;
            }
            now = reach(vars->f4, moby);
            if (before < now || now < 6.25f) {
                func_00474368(moby, 2, -1);
            } else if ((D_0021DE40 & 3) == (((s32)moby >> 8) & 3) && moby->f6A > 25) {
                if (func_004426C8(&moby->f10, 1, moby, 1.0f) && D_00239840.f18) {
                    func_00474368(moby, 2, -1);
                }
            }
            if (func_004416B0(&from, &to, kind, moby, 0)) {
                Hit *hit = &D_00239840;

                if (hit->f18) {
                    func_00474368(moby, 2, -1);
                }
                if (vars->f8 <= 0) {
                    func_00474368(moby, 2, -1);
                }
                set(&normal, hit->f40);
                vu0_normalize(&normal);
                bounce2(&vars->f10, normal);
                if (func_004730F8(vars->f4)) {
                    vars->f4 = func_L01_00424900(moby);
                }
                if (vars->f4) {
                    f32 angle = func_00454208(vec_x(vars->f4->f10) - vec_x(moby->f10), vec_y(vars->f4->f10) - vec_y(moby->f10));
                    f32 z = *((f32 *)&vars->f10 + 2);

                    vars->f10 = func_004FF948(D_00223220, speed, angle);
                    vars->f10 = vu0_set_z(vars->f10, vu0_float_x(z));
                }
                if (vars->fC == 0) {
                    func_004E2EF0(0, 0, moby);
                    vars->fC = 10;
                }
            } else {
                moby->f10 = to;
            }
            moby->f10 = vu0_add_z(moby->f10, vu0_const_x(0x3E4CCCCD));
            break;
        }
        case 2:
            if (first_time(moby)) {
    func_004E2EF0(1, 0, moby);
{ Moby *burst = (Moby *)func_0041B550(moby->f10, 0, 10, 10, 10, 10, 10, 1, 0.35f, 0.0f, 0.0f, 2.0f,
        0, 0, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
        0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(PalEffectQuad *)&D_L00_00222390);
    func_L01_00423E58(moby, moby->f10, 2.5f, vars->f0);
blast(moby, burst);
    D_L01_0022122C--;
}
            } else {
                func_0046C6B0(moby);
            }
            break;
    }
}
