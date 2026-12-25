/* cflags: -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 place;
    u8 pad4[4];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 frames;
    u8 pad18[4];
    f32 f1C;
    f32 turn;
    u8 pad24[0x33 - 0x24];
    u8 done;
    u8 pad34[0xC];
    s32 life;
} Vars;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Class;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[3];
    Class *class;
    u8 pad28[0x69 - 0x28];
    u8 f69;
    u8 pad6A[4];
    s16 sound;
    u8 pad70[0x98 - 0x70];
    s32 f98;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 marks;
} Moby;

typedef struct {
    vu0_q rows[4];
    u8 pad40[0x40];
} Place;

extern Place *D_00222A20;
extern vu0_q D_0022CF80[];
extern s32 D_0022271C;
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern f32 func_00454328(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern s32 func_004E28D8(Moby *, s16);
extern void func_004E29B8(Moby *, s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void func_L01_00572880(s32, s32);
extern s32 func_L08_00675CD8(s32);
extern void func_L08_00676060(s32);
extern void func_L08_00676190(s32);
extern void func_L13_004599A8(Moby *);
extern s32 func_L13_00459FC8(Moby *, Vars *);
extern void func_L13_0045A268(Moby *);

/* True the first time it is asked in a state. */
static __inline__ s32 entered(Moby *moby) {
    if ((moby->marks ^ 1) & 1) {
        moby->marks |= 1;
        return 1;
    }
    return 0;
}

static __inline__ f32 square_length(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 dot_xy(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_xy(vu0_mul(a, b));

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* A force field: it fades in and out, hums while it is up, and drops for good when its switch is done. */
void func_L13_00459C10(Moby *moby) {
    Vars *vars = moby->vars;
    f32 facing;

    if (func_L13_00459FC8(moby, vars) != 0) {
        return;
    }
    if (moby->f69 == 0) {
        return;
    }
    if (moby->state != 1) {
        vu0_q offset = vu0_sub_xyz(D_00222A20[vars->place].rows[3], D_0022CF80[0]);

        if (square_length(offset) < 2304.0f) {
            facing = dot_xy(D_0022CF80[2], offset);
        }
    }
    switch (moby->state) {
    case 1:
        if (entered(moby)) {
            moby->marks |= 4;
            func_004E29B8(moby, 1);
            func_004E2EF0(2, 0, moby);
            moby->f98 = 0;
        }
        vars->frames = 0;
        vars->f1C = vars->f1C - 0.120000005f > 0.0f ? vars->f1C - 0.120000005f : 0.0f;
        if ((moby->marks & 4) == 0) {
            vars->done = 0;
        }
        if (vars->done == 0) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 2:
        if (entered(moby)) {
            moby->sound = -1;
            moby->marks &= 0xFB;
            moby->f98 = moby->class->f10;
        }
        if (moby->sound != -1 && func_004E28D8(moby, moby->sound) == 0) {
            moby->sound = -1;
        }
        if (moby->sound == -1) {
            moby->sound = func_004E2EF0(1, 4, moby);
        }
        vars->f1C = vars->f1C + 0.060000002f < 1.0f ? vars->f1C + 0.060000002f : 1.0f;
        vars->frames = vars->life;
        if (func_L08_00675CD8(vars->f8) != 0 || (moby->marks & 4)) {
            func_L01_00572880(0x2869, 1);
            func_L01_00572880(0x286E, 1);
            func_L01_00572880(0x286F, 1);
            func_L01_00572880(0x2881, 1);
            func_L01_00572880(0x32F8, 1);
            vars->done = 1;
            func_L08_00676060(vars->fC);
            func_L08_00676190(vars->f10);
        }
        if (vars->done != 0) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 3:
        if (entered(moby)) {
            func_004E2EF0(0, 0, moby);
        }
        vars->f1C = 0.0f;
        if (++vars->frames >= vars->life) {
            func_00474368(moby, 2, -1);
        }
        if (vars->done != 0) {
            func_00474368(moby, 1, -1);
        }
        break;
    }
    vars->turn = func_00454328(vars->turn, 0.0010471976f);
    if (vars->f1C > 0.0f) {
        func_00449A28(&D_0022271C, func_L13_0045A268, moby);
        func_00449A28(&D_0022271C, func_L13_004599A8, moby);
    }
}
