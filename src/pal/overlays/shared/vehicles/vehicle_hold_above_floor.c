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
    u8 alpha;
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
    u8 first_joint_layer[0x80];
    u8 second_joint_layer[0x80];
    u8 third_joint_layer[0xD0];
    Moby *rider;
};

extern f32 angle_add_pal(f32, f32);
extern void moby_joint_world_matrix_pal(Moby *, s32, vu0_q *);
extern void moby_update_bounds(Moby *);
extern void moby_apply_neutral_light(Moby *);
extern void moby_motion_update(Moby *);
extern f32 moby_get_time_scale(Moby *);
extern void flying_enemy_retire(Moby *, s32);
extern void joint_layer_update(void *, void *, s32, f32, f32);
extern void matrix_make_rotation_z_level(vu0_q *, f32);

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
void vehicle_hold_above_floor(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q seat[4], turn[4];
    Moby *rider;

    if (moby != 0 && moby->state != 254 && moby->state != 253 && moby->state != 11) {
        joint_layer_update(moby, vars->first_joint_layer, 3, 0.0432f, 0.43200004f);
        joint_layer_update(moby, vars->second_joint_layer, 4, 0.0432f, 0.43200004f);
        joint_layer_update(moby, vars->third_joint_layer, 5, 0.0432f, 0.43200004f);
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
            moby_apply_neutral_light(moby);
            if (vars->rider == 0) {
                goto done;
            }
            moby_apply_neutral_light(vars->rider);
        }
        rider = vars->rider;
        if (rider != 0) {
            vars->rider->heading = angle_add_pal(rider->heading, moby_get_time_scale(moby) * 0.50265485f);
            moby_joint_world_matrix_pal(moby, 6, seat);
            matrix_make_rotation_z_level(turn, vars->rider->heading);
            multiply(vars->rider->basis, turn, seat);
            vars->rider->pos = seat[3];
            vars->rider->alpha = moby->alpha;
            vars->rider->flags &= ~0x41;
            moby_update_bounds(vars->rider);
        }
    done:
        if ((vars->flags & 0x100) && moby->state != 10) {
            flying_enemy_retire(moby, 0);
        }
    }
}
