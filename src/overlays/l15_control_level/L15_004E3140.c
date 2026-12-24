/* cflags: -mno-split-addresses */
#include "common.h"
#include "vu0.h"

typedef struct Moby Moby;
typedef struct Vars {
    char _p0[0x134];
    Moby *f134[32];
    char _p1B4[0x1E4];
    s32 f398;
} Vars;
struct Moby {
    char _p0[0x10];
    vu0_q f10;
    u8 f20;
    char _p21[0x8B];
    Vars *fAC;
    char _pB0[0xC];
    s16 fBC;
};
typedef struct Link {
    s32 f0;
    s32 f4;
} Link;

extern vu0_q D_002236A0;
extern Link *func_004765F0(Moby *);
extern void func_00474580(Moby *, Moby *, f32, s32, vu0_q, vu0_q);

static __inline__ s32 higher(f32 a, f32 b) {
    s32 r = a > b;
    return (u8)r;
}

/* The quadword (0, 0, 0, 1), made from its four words. */
static __inline__ vu0_q unit_w(void) {
    vu0_q xy, zw;
    xy = vu0_pair_const_q(0, 0);
    zw = vu0_pair_const_q(0, 0x3F800000);
    return vu0_join(xy, zw);
}

// Drops the dead enemies from the moby's list, kills those that fell out of the level, and returns how many are left.
s32 func_L15_004E3140(Moby *moby) {
    Vars *vars = moby->fAC;
    s32 special = 0;
    s32 count = 0;
    s32 i;
    Moby **slot = vars->f134;

    for (i = 0; i < 32; i++, slot++) {
        Moby *enemy = *slot;

        if (enemy != 0) {
            if (enemy->f20 == 0xFE) {
                *slot = 0;
            } else if (enemy->f20 == 0xFD || func_004765F0(enemy) == 0 ||
                       (func_004765F0(enemy)->f4 & 0x100)) {
                *slot = 0;
            } else {
                if (higher(vu0_lane_z(D_002236A0) - 10.0f, vu0_lane_z((*slot)->f10))) {
                    func_00474580(*slot, moby, 1000.0f, 0x800, moby->f10,
                                  unit_w());
                }
                if (enemy->fBC == 0x2130) {
                    special++;
                }
                count++;
            }
        }
    }
    vars->f398 = special;
    return count;
}
