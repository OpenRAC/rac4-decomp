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

extern s32 D_0021DE40;
extern s32 D_0021DE98;
extern Hero *D_0021EE38;
extern Moby *D_002214F4;
extern Cuboid *D_L01_00222EA0;

extern void func_00474368(Moby *, s32, s32);
extern f32 func_00476080(f32 *, f32, f32);
extern void func_L01_0048A378(Moby *);
extern void func_L01_0048A850(Moby *);
extern void func_L01_0048AA78(Moby *);
extern s32 func_L01_0048AA90(Moby *);
extern s32 func_L01_005A89C0(Moby *);
extern s32 func_L01_005A89F8(Moby *);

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
void func_L01_00489FA8(Moby *moby) {
    Vars *vars = moby->fAC;

    if (D_0021DE98 == 0x336) {
        return;
    }
    if (moby->f20 == 0) {
        func_L01_0048A850(moby);
    }
    switch (moby->f20) {
    case 1:
        if (state_begins(moby)) {
            func_L01_005A89C0(moby);
            func_L01_0048AA78(moby);
            func_L01_0048A378(moby);
        }
        if ((D_0021DE40 & 0x1F) == (((s32)moby >> 8) & 0x1F)) {
            s32 wanted = 0;
            s32 follow = vars->f94;
            s32 i;

            for (i = 0; i < 4; i++) {
                if (vars->f74[i] != -1) {
                    Moby *other = (Moby *)((vars->f74[i] << 8) + (s32)D_002214F4);

                    if (other->f20 != 0xFE) {
                        if (other->f20 != 0xFD && ((other->f30 & 0x104100000000) != 0x4100000000 || other->f98 != 0)) {
                            wanted = 1;
                        }
                    }
                }
            }
            if (follow != 0) {
                if (less(square_distance(D_0021EE38->fA0, D_L01_00222EA0[vars->f6C].f30),
                         square_distance(D_0021EE38->fA0, D_L01_00222EA0[vars->f68].f30))) {
                    wanted = 1;
                }
            }
            if (wanted) {
                func_L01_005A89C0(moby);
            } else {
                func_L01_005A89F8(moby);
            }
        }
        if (func_L01_0048AA90(moby)) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        if (state_begins(moby)) {
            func_L01_005A89C0(moby);
        }
        func_00476080(&vars->f90, 1.0f, 0.036000002f);
        func_L01_0048A378(moby);
        if (!func_L01_0048AA90(moby)) {
            func_00474368(moby, 4, -1);
        } else if (vars->f90 >= 1.0f) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 3:
        if (state_begins(moby)) {
            vars->f70->f18 = 0;
        }
        func_L01_0048A378(moby);
        if (!func_L01_0048AA90(moby)) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        if (state_begins(moby)) {
            vars->f70->f18 = 1;
        }
        func_00476080(&vars->f90, 0.0f, 0.036000002f);
        func_L01_0048A378(moby);
        if (func_L01_0048AA90(moby)) {
            func_00474368(moby, 2, -1);
        } else if (vars->f90 <= 0.0f) {
            func_00474368(moby, 1, -1);
        }
        break;
    }
    moby->fBE &= 0xFB;
    moby->f10 = vars->fE0;
}
