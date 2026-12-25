/* Not matching yet: SIZE ours 1636 / disc 1664 (tools/try_func.py func_L01_004F52F0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x40];
    vu0_q *(*f40)(void *);
} Actions;

typedef struct {
    u8 pad00[0x38];
    u8 f38;
    s8 f39;
    u8 pad3A[0x41 - 0x3A];
    u8 f41;
    u8 pad42[0x4C - 0x42];
    Actions *f4C;
    u8 pad50[0xC8 - 0x50];
    s16 fC8[4];
    u8 padD0[0x270 - 0xD0];
    vu0_q f270[4];
    u8 f2B0[4];
    f32 f2B4[4];
    s8 f2C4[4];
} Mover;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xB8 - 0x21];
    void *fB8;
    u8 padBC[4];
    vu0_q basis[3];
} Owner;

extern s32 D_003ABAB0[4][2];
extern vu0_q *D_00222558;
extern vu0_q D_00222580[];

extern s32 func_L01_004F3220(s32);
extern f32 func_00474818(vu0_q, vu0_q, s32, void *, f32);
extern void func_L01_004F4BB8(Owner *, Mover *, f32);

/* How far a sphere gets from one point to another. */
static __inline__ f32 trace(vu0_q from, vu0_q to, s32 flags) {
    return func_00474818(from, to, flags, 0, 1.5f);
}

/* Whether both legs of a side hang free; across is the sum of their reaches. */
static __inline__ s32 hanging(const Mover *mover, s32 side, f32 *across) {
    s32 j;

    *across = 0.0f;
    for (j = 0; j < 2; j++) {
        s32 leg = D_003ABAB0[side][j];

        if (mover->f2B0[leg] || mover->f2C4[leg] >= 0) {
            return 0;
        }
        *across += mover->f2B4[leg];
    }
    return 1;
}

/* Direction i in the mover's frame, made level and of length 1. */
static __inline__ void side_way(vu0_q *way, s32 i, const vu0_q *basis) {
    *way = vu0_turn(D_00222558[i], basis);
    *way = vu0_set_z(*way, vu0_const_x(0));
    vu0_normalize(way);
}

/* Looks for a side on which both legs stand higher than the legs across: a step to climb. Starts the climb where the way
 * up is free, else pushes the mover away from the last side that was blocked. */
void func_L01_004F52F0(Owner *owner, Mover *mover) {
    vu0_q way;
    vu0_q *velocity = mover->f4C->f40(owner->fB8);
    s32 blocked;
    s32 i, j;

    if (owner->state != 3 || ((f32 *)velocity)[2] < 0.016666668f) {
    blocked = -1;
    for (i = 0; i < 4; i++) {
        f32 sum = 0.0f, ground = 0.0f, high = 0.0f, low = 1024.0f, across;
        s32 other, leg;
        const s32 *legs;
        vu0_q from, to, middle, outer;

        for (j = 0; j < 2 && mover->f2B0[leg = D_003ABAB0[i][j]] && func_L01_004F3220(mover->fC8[leg]); j++) {
            f32 reach = mover->f2B4[leg];

            ground += ((f32 *)&mover->f270[leg])[2];
            sum += reach;
            high = fmax_asm(high, reach);
            low = fmin_asm(low, reach);
        }
        if (j != 2) {
            continue;
        }
        if (high - low > 2.0f) {
            continue;
        }
        ground = ((f32 *)&owner->position)[2] - ground * 0.5f;
        if (ground > 1.0f) {
            continue;
        }
        other = (i + 2) % 4;
        sum *= 0.5f;
        across = 0.0f;
        for (j = 0; j < 2 && !mover->f2B0[leg = D_003ABAB0[other][j]] && mover->f2C4[leg] < 0; j++) {
            across += mover->f2B4[leg];
        }
        if (j != 2) {
            continue;
        }
        if (sum - across * 0.5f < 3.5f) {
            continue;
        }
        side_way(&way, i, owner->basis);
        from = vu0_add_xyz(owner->position, vu0_scale_xyz(owner->basis[2], vu0_const_x(0x3F59999A)));
        to = vu0_set_z(from, vu0_float_x(sum + 2.0f));
        if (trace(from, to, 0x10006) < 1.0f) {
            blocked = i;
            continue;
        }
        middle = D_00222580[0];
        for (j = 0; j < 2; j++) {
            leg = D_003ABAB0[i][j];
            middle = vu0_add_xyz(middle, mover->f270[leg]);
        }
        outer = vu0_scale_xyz(middle, vu0_const_x(0x3F000000));
        outer = vu0_add_xyz(outer, vu0_scale_xyz(way, vu0_const_x(0x40800000)));
        outer = vu0_copy_z(outer, to);
        if (trace(to, outer, 0x10006) < 1.0f) {
            blocked = i;
            continue;
        }
        if (trace(vu0_to_quad(outer), vu0_set_z(outer, vu0_float_x(sum - 2.5f)), 6) == 1.0f) {
            blocked = i;
            continue;
        }
        mover->f38 = 1;
        *velocity = vu0_scale_xyz(way, vu0_const_x(0x3E4CCCCE));
        func_L01_004F4BB8(owner, mover, sum + 2.0f - ((f32 *)&owner->position)[2]);
        mover->f39 = i;
        break;
    }
    if (blocked >= 0) {
        f32 part;

        if (mover->f41 < 30) {
            mover->f41++;
        }
        side_way(&way, blocked, owner->basis);
        part = fmax_asm(fmin_asm(mover->f41 / 30.0f, 1.0f), 0.0f);
        way = vu0_scale_xyz(way, vu0_float_x(-(part * 0.10833334f)));
        *velocity = vu0_set_xy(*velocity, vu0_lerp_xy(*velocity, way, vu0_float_x(part * part * 0.8f)));
    } else {
        mover->f41 = 0;
    }
    } else {
        mover->f41 = 0;
    }
}
