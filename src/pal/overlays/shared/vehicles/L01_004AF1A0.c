/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Vars Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[2];
    u8 f23;
    u8 pad24[0x10];
    u16 flags;
    u8 pad36[0x76];
    Vars *vars;
    u8 padB0[0xC];
    s16 o_class;
    u8 padBE[2];
    vu0_q basis[3];
    u8 padF0[8];
    f32 heading;
} Moby;

struct Vars {
    u8 pad0[0x54];
    s32 flags;
    u8 pad58[0xDC];
    f32 floor_height;
    u8 pad138[0x308];
    u8 f440[0x80];
    u8 f4C0[0x80];
    u8 f540[0xD0];
    Moby *rider;
};

extern f32 func_00454328(f32, f32);
extern void func_0046D160(Moby *, s32, vu0_q *);
extern void moby_update_bounds(Moby *);
extern void func_0047F5F8(Moby *);
extern void moby_motion_update(Moby *);
extern f32 func_00489510(Moby *);
extern void func_L01_004AF568(Moby *, s32);
extern void joint_layer_update(void *, void *, s32, f32, f32);
extern void func_L01_00657240(vu0_q *, f32);

/* Whether the first height is under the second. */
static __inline__ s32 under(f32 z, f32 floor) {
    return z < floor;
}

/* The product of two matrices without their last rows. */
static __inline__ void multiply(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q x = b[0];
    vu0_q y = b[1];
    vu0_q z = b[2];
    vu0_q p = a[0];
    vu0_q q = a[1];
    vu0_q r = a[2];
    s32 acc;

    out[0] = vu0_turn_row(p, x, y, z, acc);
    out[1] = vu0_turn_row(q, x, y, z, acc);
    out[2] = vu0_turn_row(r, x, y, z, acc);
}

/* Keeps a vehicle above its lowest height and carries its rider along. */
void func_L01_004AF1A0(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q seat[4], turn[4];
    Moby *rider;

    if (moby != 0 && moby->state != 254 && moby->state != 253 && moby->state != 11) {
        joint_layer_update(moby, vars->f440, 3, 0.0432f, 0.43200004f);
        joint_layer_update(moby, vars->f4C0, 4, 0.0432f, 0.43200004f);
        joint_layer_update(moby, vars->f540, 5, 0.0432f, 0.43200004f);
        if (moby->state != 10) {
            f32 z;

            if ((u8)under(vec_z(moby->pos) - 3.0f, vars->floor_height)) {
                moby->pos = vu0_set_z(moby->pos, vu0_float_x(vars->floor_height + 3.0f));
            }
            moby_motion_update(moby);
            z = vec_z(moby->pos);
            if ((u8)under(z - 2.0f, vars->floor_height)) {
                moby->pos = vu0_set_z(moby->pos, vu0_float_x(vars->floor_height + 2.0f));
            } else if ((u8)under(z - 3.0f, vars->floor_height)) {
                moby->pos = vu0_add_z(moby->pos, vu0_float_x((vars->floor_height + 3.0f - z) * 0.20000002f));
            }
        }
        if (moby->o_class == 10070) {
            func_0047F5F8(moby);
            if (vars->rider == 0) {
                goto done;
            }
            func_0047F5F8(vars->rider);
        }
        rider = vars->rider;
        if (rider != 0) {
            vars->rider->heading = func_00454328(rider->heading, func_00489510(moby) * 0.50265485f);
            func_0046D160(moby, 6, seat);
            func_L01_00657240(turn, vars->rider->heading);
            multiply(vars->rider->basis, turn, seat);
            vars->rider->pos = seat[3];
            vars->rider->f23 = moby->f23;
            vars->rider->flags &= ~0x41;
            moby_update_bounds(vars->rider);
        }
    done:
        if ((vars->flags & 0x100) && moby->state != 10) {
            func_L01_004AF568(moby, 0);
        }
    }
}
