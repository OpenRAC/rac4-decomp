/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x50];
    u8 f50[0x50];
    s32 fA0;
    s32 fA4;
    u8 padA8[8];
    f32 fB0;
    s32 fB4;
    f32 fB8;
    u8 fBC;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x60 - 0x21];
    s32 f60;
    u8 pad64[5];
    u8 f69;
    u8 pad6A[0xAC - 0x6A];
    Vars *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    u8 padBE[0xF0 - 0xBE];
    vu0_q fF0;
} Moby;

typedef struct {
    vu0_q f0[8];
} Cuboid;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *f1C;
} Sound;

extern Cuboid *D_00222EA0;
extern void func_L05_003E4548(Moby *);
extern void func_L05_003E45A8(Moby *);
extern s32 func_L05_003E4678(Moby *);
extern s32 func_L05_003E4730(Moby *);
extern s32 func_L05_003E47B8(Moby *);
extern f32 func_L05_003E4800(Moby *, f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00454158(f32);
extern s32 func_00454480(s32, s32, f32);
extern Sound *func_004546C8(s16);
extern void func_00474368(Moby *, s32, s32);
extern f32 func_004763B0(f32 *, f32 *, f32, f32, f32, f32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void func_004E2938(s32, Moby *);
extern void func_L01_0059DF50(void *, vu0_q, vu0_q *, vu0_q *);

static __inline__ void start_sound(Moby *moby) {
    if (moby->fBC == 0x2607) {
        func_004E2EF0(0, 0, moby);
    } else if (moby->fBC == 0x2450) {
        func_004E2EF0(1, 0, moby);
    }
}

static __inline__ void stop_sound(Moby *moby) {
    if (moby->fBC == 0x2607) {
        func_004E2EF0(2, 0, moby);
    } else if (moby->fBC == 0x2450) {
        func_004E2EF0(2, 0, moby);
    }
}

static __inline__ s32 sound_alive(Moby *moby, s16 handle) {
    s32 alive = 0;
    Sound *sound = func_004546C8(handle);

    if (sound != 0 && moby == sound->f1C) {
        alive = sound->f10 != 0;
    }
    return alive;
}

static __inline__ s32 is_above(vu0_q place, f32 z) {
    return vec_z(place) >= z;
}

static __inline__ s32 is_below(vu0_q place, f32 z) {
    return vec_z(place) <= z;
}

/* Moves the lift's height towards to. */
static __inline__ void slide(Moby *moby, f32 *speed, f32 to) {
    f32 z = vu0_lane_z(moby->f10);

    func_004763B0(&z, speed, to, 0.004f, 0.004f, 0.32000002f);
    moby->f10 = vu0_set_z(moby->f10, vu0_load_x(z));
}

/* Runs a lift: its light pulses, it calls for the players or lets them go, rides up and down between its two places, and carries what stands on it. */
void func_L05_003E4038(Moby *moby) {
    vu0_q turn[1];
    vu0_q old;
    Vars *vars;

    if (moby->f20 == 0) {
        func_L05_003E4548(moby);
    }
    vars = moby->fAC;
    vars->fB8 = func_00454328(vars->fB8, 0.06283186f);
    moby->f60 = func_00454480(0x80A0A0A0, 0x80404040, fabs_asm(func_00454158(vars->fB8)));
    old = moby->f10;
    turn[0] = moby->fF0;
    switch (moby->f69) {
    case 1:
        if (func_L05_003E4730(moby)) {
            if (moby->f20 == 1 || moby->f20 == 2) {
                vars->fBC = 1;
                start_sound(moby);
            } else {
                vars->fBC = 0;
                stop_sound(moby);
            }
            moby->f69 = 2;
        } else {
            s32 open = func_L05_003E4678(moby);

            if (vars->fBC != open) {
                vars->fBC = open;
                if (open == 1) {
                    start_sound(moby);
                } else {
                    stop_sound(moby);
                }
            }
        }
        break;
    case 2:
        if ((vars->fBC == 0 && moby->f20 == 1) || (vars->fBC == 1 && moby->f20 == 3)) {
            if (!func_L05_003E47B8(moby)) {
                moby->f69 = 1;
            }
        }
        break;
    }
    switch (moby->f20) {
    case 1:
        if (vars->fBC == 1) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        if (vars->fBC == 0) {
            func_00474368(moby, 4, -1);
        } else {
            f32 end = vu0_lane_z(D_00222EA0[vars->fA0].f0[3]);

            slide(moby, &vars->fB0, end);
            if ((u8)is_above(moby->f10, end)) {
                moby->f10 = vu0_set_z(moby->f10, vu0_float_x(end));
                func_00474368(moby, 3, -1);
            }
            func_L05_003E45A8(moby);
        }
        break;
    case 3:
        if (vars->fBC == 0) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        if (vars->fBC == 1) {
            func_00474368(moby, 2, -1);
        } else {
            f32 end = vu0_lane_z(D_00222EA0[vars->fA4].f0[3]);

            slide(moby, &vars->fB0, func_L05_003E4800(moby, end));
            if ((u8)is_below(moby->f10, end)) {
                moby->f10 = vu0_set_z(moby->f10, vu0_float_x(end));
                func_00474368(moby, 1, -1);
            }
            func_L05_003E45A8(moby);
        }
        break;
    }
    if (moby->f20 == 2 || moby->f20 == 4) {
        if (!sound_alive(moby, vars->fB4)) {
            if (moby->fBC == 0x2607) {
                vars->fB4 = func_004E2EF0(1, 4, moby);
            } else if (moby->fBC == 0x2450) {
                vars->fB4 = func_004E2EF0(0, 4, moby);
            }
        }
        func_L05_003E4730(moby);
    } else if (vars->fB4 != -1) {
        if (moby->fBC == 0x2607) {
            func_004E2938(1, moby);
            vars->fB4 = -1;
        } else if (moby->fBC == 0x2450) {
            func_004E2938(0, moby);
            vars->fB4 = -1;
        }
    }
    func_L01_0059DF50(vars->f50, vu0_sub_xyz(moby->f10, old), &turn[0], &moby->fF0);
}
