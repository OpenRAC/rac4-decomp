/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x18];
    s32 f18;
} Link;

typedef struct {
    u8 pad00[0x68];
    s32 f68;
    s32 f6C;
    Link *f70;
    s32 f74[4];
    u8 pad84[0xC];
    f32 f90;
    s32 f94;
    u8 pad98[0x48];
    vu0_q fE0;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0xF];
    u64 f30;
    u8 pad38[0x60];
    s32 f98;
    u8 pad9C[0x10];
    Vars *fAC;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF[0x41];
} Moby;

typedef struct {
    u8 pad00[0x30];
    vu0_q f30;
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    u8 pad00[0xA0];
    vu0_q fA0;
} Hero;

extern s32 D_0021DDB8;
extern s32 D_0021DE10;
extern Hero *D_0021E808;
extern Moby *D_00222D14;
extern Cuboid *D_00222DA0;

extern void func_00473A88(Moby *, s32, s32);
extern f32 func_004757A0(f32 *, f32, f32);
extern void func_L01_00488CD0(Moby *);
extern void func_L01_004891A8(Moby *);
extern void func_L01_004893D0(Moby *);
extern s32 func_L01_004893E8(Moby *);
extern s32 func_L01_005A4648(Moby *);
extern s32 func_L01_005A4680(Moby *);

/* 1 the first time it is asked in a state. */
static __inline__ s32 state_begins(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* The square of the distance of two points on the ground. */
static __inline__ f32 square_distance(vu0_q from, vu0_q to) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_xy(vu0_square(vu0_sub_xyz(from, to)));

    saved[0] = sum;
    return vu0_read_x(sum);

}

static __inline__ s32 less(f32 a, f32 b) {
    return a < b;
}

/* Updates a platform that waits at one end, moves to the other while something stands on it or the player is nearer
   to that end, and comes back. */
void func_L01_00488900(Moby *moby) {
    Vars *vars = moby->fAC;

    if (D_0021DE10 == 0x336) {
        return;
    }
    if (moby->f20 == 0) {
        func_L01_004891A8(moby);
    }
    switch (moby->f20) {
    case 1:
        if (state_begins(moby)) {
            func_L01_005A4648(moby);
            func_L01_004893D0(moby);
            func_L01_00488CD0(moby);
        }
        if ((D_0021DDB8 & 0x1F) == (((s32)moby >> 8) & 0x1F)) {
            s32 wanted = 0;
            s32 follow = vars->f94;
            s32 i;

            for (i = 0; i < 4; i++) {
                if (vars->f74[i] != -1) {
                    Moby *other = (Moby *)((vars->f74[i] << 8) + (s32)D_00222D14);

                    if (other->f20 != 0xFE) {
                        if (other->f20 != 0xFD && ((other->f30 & 0x104100000000) != 0x4100000000 || other->f98 != 0)) {
                            wanted = 1;
                        }
                    }
                }
            }
            if (follow != 0) {
                if (less(square_distance(D_0021E808->fA0, D_00222DA0[vars->f6C].f30),
                         square_distance(D_0021E808->fA0, D_00222DA0[vars->f68].f30))) {
                    wanted = 1;
                }
            }
            if (wanted) {
                func_L01_005A4648(moby);
            } else {
                func_L01_005A4680(moby);
            }
        }
        if (func_L01_004893E8(moby)) {
            func_00473A88(moby, 2, -1);
        }
        break;
    case 2:
        if (state_begins(moby)) {
            func_L01_005A4648(moby);
        }
        func_004757A0(&vars->f90, 1.0f, 0.03f);
        func_L01_00488CD0(moby);
        if (!func_L01_004893E8(moby)) {
            func_00473A88(moby, 4, -1);
        } else if (vars->f90 >= 1.0f) {
            func_00473A88(moby, 3, -1);
        }
        break;
    case 3:
        if (state_begins(moby)) {
            vars->f70->f18 = 0;
        }
        func_L01_00488CD0(moby);
        if (!func_L01_004893E8(moby)) {
            func_00473A88(moby, 4, -1);
        }
        break;
    case 4:
        if (state_begins(moby)) {
            vars->f70->f18 = 1;
        }
        func_004757A0(&vars->f90, 0.0f, 0.03f);
        func_L01_00488CD0(moby);
        if (func_L01_004893E8(moby)) {
            func_00473A88(moby, 2, -1);
        } else if (vars->f90 <= 0.0f) {
            func_00473A88(moby, 1, -1);
        }
        break;
    }
    moby->fBE &= 0xFB;
    moby->f10 = vars->fE0;
}
