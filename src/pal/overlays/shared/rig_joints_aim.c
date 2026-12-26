/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec4;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x69 - 0x21];
    u8 substate;
    u8 pad6A[0xC0 - 0x6A];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    s32 joint;
    s32 slot;
    u8 pad08[0x10];
} Gun;

typedef struct {
    u8 pad00[8];
    s32 count;
    Gun *guns;
    u8 pad10[0xC];
    f32 heading;
    f32 limit;
    s32 delay;
    f32 spread;
    f32 range;
} Config;

typedef struct {
    u8 pad00[0x60];
    Vec4 angle;
    u8 pad70[0x10];
} Slot;

typedef struct {
    u8 pad000[0x50];
    vu0_q f50;
    s32 f60;
    u8 pad064[0x164 - 0x64];
    s16 fullTime;
    u8 pad166[0x16D - 0x166];
    u8 f16D;
    u8 pad16E[2];
    Moby *rider;
    Config *config;
    u8 pad178[4];
    s32 f17C;
    u8 pad180[0x1C0 - 0x180];
    s32 wait;
    s32 time;
    u8 pad1C8[8];
    void *f1D0;
    u8 pad1D4[0x1E0 - 0x1D4];
    Slot slots[23];
    vu0_q lookAt;
    u8 padD70[0xDD0 - 0xD70];
    vu0_q muzzle;
} Vars;

extern s32 timer_tick_pal(s32 *);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern void matrix_get_euler_angles_pal(vu0_q *, f32 *);
extern void rig_joint_angles_clamp(Moby *, Vars *, Gun *, f32 *);
extern s32 spawn_wave_is_finished(void *);
extern void moby_set_mode_level(Moby *, s32);
extern void joint_layer_update(Moby *, void *, s32, f32, f32);
extern s32 func_L01_005A72B8(Moby *, vu0_q *);

/* The level direction of a heading. */
static __inline__ vu0_q direction_of(f32 angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q v, lanes;

    lanes = vu0_call_c60(angle, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_set_xyz(v, vu0_pack(vu0_pair_floats(sc[1], sc[0]), vu0_pair_const(0, 0)));
}

/* A vector of length one in the same direction. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;
    vu0_q *unit = &r;

    r = v;
    vu0_normalize(unit);
    return r;
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

static __inline__ f32 dot_xy(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_mul(a, b));
    return vu0_read_x(saved[0]);
}

/* Whether a direction lies outside the cone of a carrier's guns. */
static __inline__ s32 outside(vu0_q a, vu0_q b, Config *config) {
    s32 far = dot_xy(a, b) < config->limit;

    return (u8)far;
}

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The rows of a turn about x, y and z. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Turns three rows by three others. */
static __inline__ void turn_rows(vu0_q *out, const vu0_q *in, const vu0_q *by) {
    vu0_q x = by[0], y = by[1], z = by[2];
    s32 acc;

    out[0] = vu0_turn_row(in[0], x, y, z, acc);
    out[1] = vu0_turn_row(in[1], x, y, z, acc);
    out[2] = vu0_turn_row(in[2], x, y, z, acc);
}

/* Lets the time between two shots run, but not below the delay. */
static __inline__ void hold_fire(Vars *vars, Config *config) {
    timer_tick_pal(&vars->wait);
    if (vars->wait < config->delay) {
        vars->wait = config->delay;
    }
}

/* Aims the guns of a carrier at its target and fires when the time has come; without a target they go back to rest. */
void rig_joints_aim(Moby *moby, Vars *vars) {
    Vec4 angle;
    vu0_q rows[3];
    vu0_q turned[3];
    vu0_q inverse[3];
    Config *config = vars->config;
    vu0_q point, forward;
    Gun *gun;
    Slot *slot;
    s32 i;

    if (config->count == 0) {
        return;
    }
    forward = direction_of(angle_add_pal(moby->angle[2], config->heading));
    {
        vu0_q diff, toward, spot;
        f32 dist, offset, lift;

        point = vu0_turn(vars->muzzle, moby->basis);
        point = vu0_add_xyz(point, moby->position);
        diff = vars->lookAt;
        diff = vu0_sub_xyz(diff, point);
        toward = unit_of(vu0_set_z(diff, vu0_const_x(0)));
        if (moby->state < 2 || vars->fullTime == 0 || (vars->f16D != 0 && moby->state < 3) ||
            (vars->time <= 0 && (moby->substate == 3 || vars->f60 == 0 || !func_L01_005A72B8(moby, &vars->f50) ||
                                 outside(toward, forward, config)))) {
            hold_fire(vars, config);
            gun = config->guns;
            for (i = 0; i < config->count; i++, gun++) {
                slot = &vars->slots[gun->slot];
                qzero_r(&slot->angle);
                joint_layer_update(vars->rider, slot, gun->joint, 0.0432f, 0.43200004f);
            }
            return;
        }
        if (moby->substate == 3) {
            hold_fire(vars, config);
        } else if (timer_tick_pal(&vars->wait) && moby->substate != 2) {
            if (vars->f17C == 0 || vars->f1D0 == NULL || spawn_wave_is_finished(vars->f1D0) || moby->state == 4) {
                moby_set_mode_level(moby, 2);
            }
        }
        dist = length_xy(diff);
        if (dist < config->spread * 0.5f + config->range) {
            offset = config->range - dist;
        } else {
            offset = config->spread * -0.5f;
        }
        if (vars->time > 0) {
            lift = (f32)vars->time / (f32)vars->fullTime;
            lift = offset + config->spread * (1.0f - lift);
        } else {
            lift = offset;
        }
        spot = vu0_scale_xyz(toward, vu0_float_x(lift));
        vu0_transpose3(inverse, moby->basis);
        qzero_r(&angle);
        spot = vu0_add_xyz(spot, vars->lookAt);
        gun = config->guns;
        for (i = 0; i < config->count; i++, gun++) {
            vu0_q way;

            slot = &vars->slots[gun->slot];
            moby_joint_world_position_pal(vars->rider, gun->joint, &point);
            way = vu0_sub_xyz(spot, point);
            angle.f[1] = -math_atan2_pal(length_xy(way), vec_z(way));
            angle.f[2] = math_atan2_pal(vec_x(way), vec_y(way));
            euler_basis(rows, angle.f);
            turn_rows(turned, rows, inverse);
            matrix_get_euler_angles_pal(turned, slot->angle.f);
            rig_joint_angles_clamp(moby, vars, gun, slot->angle.f);
            joint_layer_update(vars->rider, slot, gun->joint, 0.0432f, 0.43200004f);
        }
    }
}
