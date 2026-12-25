/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x31];
    u8 f31;
    u8 pad32[0x2];
    u16 f34;
} Part;

typedef struct {
    s32 f0;
    Part *f4;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    u8 pad10[0x8];
    s32 f18;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x8B];
    Vars *fAC;
    u8 padB0[0xE];
    u8 fBE;
} Moby;

typedef struct {
    u8 pad00[0xA0];
    vu0_q fA0;
} Player;

extern s32 *D_0021DE2C;

extern s32 func_00453D20(s16 *);
extern void func_0046C6B0(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern Player *func_00511CC0(s32);
extern void *func_L01_004B12C8(void);
extern void func_L01_004B1110(void *, s32, s32, s32);
extern void func_L01_004B1818(Moby *);
extern void func_L01_004B18A8(Moby *, Part *);
extern s32 func_L01_004B1960(Moby *);
extern s32 func_L01_004B1D28(Moby *);

/* 1 the first time it is asked in a state. */
static __inline__ s32 state_begins(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

static __inline__ void show(Vars *vars) {
    vars->f4->f34 &= ~1;
    vars->f4->f31 = 1;
}

static __inline__ void hide(Vars *vars) {
    vars->f4->f34 |= 1;
    vars->f4->f31 = 0;
}

static __inline__ f32 square_distance(vu0_q from, vu0_q to) {
    vu0_q saved[1];
    vu0_q offset = vu0_sub_xyz(from, to);
    vu0_q sum = vu0_sum_lo_xyz(vu0_square(offset), vu0_ones());

    saved[0] = sum;
    return vec_x(sum);
}

/* Updates a weapon that lies in the level: gives it to the first player within 2 units, then waits until it comes
   back or goes away with it. */
void func_L01_004B13C8(Moby *moby) {
    Vars *vars;
    s32 i;

    if (moby->f20 == 0) {
        func_L01_004B1818(moby);
    }
    vars = moby->fAC;
    switch (moby->f20) {
    case 1:
        if (vars->f4 == 0 && !func_L01_004B1D28(moby)) {
            func_0046C6B0(moby);
            return;
        }
        if (state_begins(moby)) {
            show(vars);
        }
        func_L01_004B18A8(moby, vars->f4);
        if (vars->fE != 0 && func_00453D20(&vars->fC)) {
            func_0046C6B0(moby);
            return;
        }
        for (i = 0; i < *D_0021DE2C; i++) {
            if (square_distance(func_00511CC0(i)->fA0, moby->f10) < 4.0f) {
                hide(vars);
                func_L01_004B1110(func_L01_004B12C8(), i, vars->f0, vars->f8);
                if (vars->fA > 0) {
                    func_00474368(moby, 2, -1);
                } else if (vars->f18 <= 0) {
                    func_0046C6B0(moby);
                }
                return;
            }
        }
        break;
    case 2:
        if (state_begins(moby)) {
            vars->fC = vars->fA * 50.0f;
        }
        if (func_00453D20(&vars->fC)) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 4: {
        s32 done;

        if (vars->f4 == 0 && !func_L01_004B1D28(moby)) {
            func_0046C6B0(moby);
            return;
        }
        if (state_begins(moby)) {
            show(vars);
        }
        done = func_L01_004B1960(moby);
        func_L01_004B18A8(moby, vars->f4);
        if (done) {
            vars->fC = 400;
            func_00474368(moby, 1, -1);
        }
        break;
    }
    }
}
