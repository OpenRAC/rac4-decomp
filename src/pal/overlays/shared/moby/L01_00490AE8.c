/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 p0[0x18];
    f32 f18;
    f32 f1C;
    s32 f20;
} Vars;

typedef struct {
    u8 p0[0x10];
    union {
        vu0_q q;
        f32 f[4];
    } pos;
    u8 f20;
    u8 p21[2];
    u8 f23;
    u8 p24[0xAC - 0x24];
    Vars *vars;
    u8 pB0[0xBE - 0xB0];
    u8 fBE;
} Moby;

extern void func_L01_00490D58(Moby *);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern s32 func_00472E70(s32, s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern s32 func_00453CE8(s32 *);
extern void func_L01_00490DA8(Moby *);
extern void func_00474368(Moby *, s32, s32);

/* Whether this is the first update since the last change of state. */
static __inline__ s32 is_first(Moby *moby) {
    u8 flags = moby->fBE;

    if ((flags ^ 1) & 1) {
        moby->fBE = flags | 1;
        return 1;
    }
    return 0;
}

/* Whether a height is above the ground. */
static __inline__ s32 is_above(f32 height, Vars *vars) {
    s32 above = vars->f18 < height;

    return (u8)above;
}

/* Whether the object has gone below the ground. */
static __inline__ s32 is_below(Moby *moby, Vars *vars) {
    s32 below = vec_z(moby->pos.q) < vars->f18;

    return (u8)below;
}

/* Whether an object at a height lies on the ground and is no longer transparent. */
static __inline__ s32 has_landed(Moby *moby, f32 height, Vars *vars) {
    s32 landed = 0;

    if (height <= vars->f18) {
        landed = (s8)moby->f23 < 0;
    }
    return (u8)landed;
}

/* Updates an object that fades in while it falls to the ground, faster every frame; once it lies there it goes to its
   next state. */
void func_L01_00490AE8(Moby *moby) {
    Vars *vars;
    f32 height;

    if (moby->f20 == 0) {
        func_L01_00490D58(moby);
    }
    vars = moby->vars;
    if (moby->f20 == 3) {
        if (is_first(moby)) {
            func_004E2EF0(0, 0, moby);
            vars->f18 = 0.0f;
            vars->f1C = 0.40000004f;
            vars->f20 = func_00472E70(0, 0x21);
        }
        if (vars->f18 <= 0.0f) {
            f32 ground = collision_ground_height(moby->pos.q, 0, 0, 0.5f, 32.0f);

            if (ground > 0.0f) {
                vars->f18 = ground;
            }
        }
        if (func_00453CE8(&vars->f20)) {
            if (vars->f1C < 0.8000001f) {
                vars->f1C += 0.008f;
            }
            height = vec_z(moby->pos.q);
            if (is_above(height, vars)) {
                moby->pos.q = vu0_sub_z(moby->pos.q, vu0_load_x(vars->f1C));
                if (is_below(moby, vars)) {
                    moby->pos.q = vu0_set_z(moby->pos.q, vu0_float_x(vars->f18));
                }
            }
        }
        if ((s8)moby->f23 >= 0) {
            moby->f23 += 9.6f;
            if (moby->f23 > 0x80) {
                moby->f23 = 0x80;
            }
        }
        height = moby->pos.f[2];
        if (has_landed(moby, height, vars)) {
            func_004E2EF0(1, 0, moby);
            func_L01_00490DA8(moby);
            func_00474368(moby, 4, -1);
        }
    }
}
