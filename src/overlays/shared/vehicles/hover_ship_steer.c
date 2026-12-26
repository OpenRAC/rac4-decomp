/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x100];
    f32 turn_axis;
    f32 pitch_axis;
    f32 strafe_axis;
    f32 thrust_axis;
    u8 pad110[0x1A0 - 0x110];
    s32 buttons;
} Pad;

typedef struct {
    u8 pad0[0x2F0];
    s32 f2F0;
    u8 pad2F4[0x3BA - 0x2F4];
    s16 f3BA;
    u8 pad3BC[0x266D - 0x3BC];
    u8 f266D;
    u8 pad266E[0x2F00 - 0x266E];
    Pad *pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 player_index;
} Driver;

typedef struct {
    u8 pad0[0x250];
    vu0_q velocity;
    u8 pad260[0x2B8 - 0x260];
    Driver *driver;
    u8 pad2BC[0x2D8 - 0x2BC];
    s32 flags;
    u8 pad2DC[4];
    u8 has_ground_below;
    u8 pad2E1[0x2F0 - 0x2E1];
    f32 speed;
} Ship;

typedef struct {
    u8 pad0[0x170];
    Ship *vehicle;
    f32 pitch;
    u8 pad178[0x1D6 - 0x178];
    u8 f1D6;
    u8 pad1D7[0x1FC - 0x1D7];
    f32 thrust;
    u8 pad200[8];
    f32 f208;
    u8 pad20C[4];
    f32 f210;
    u8 pad214[0x22C - 0x214];
    f32 ground_height;
    u8 pad230[0x2A0 - 0x230];
    vu0_q velocity;
    f32 tilt_velocity[2];
    f32 turn_rate;
    u8 pad2BC[4];
    f32 tilt_angle[2];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[2];
    vu0_q axes[3];
    f32 rotation[4];
} Object;

typedef struct {
    u8 pad0[0x18];
    Object *moby;
    u8 pad1C[4];
    vu0_q position;
} Hit;

typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

typedef struct {
    u8 pad0[0xA8];
    u8 control_schemes[0x20];
} Options;

s32 D_002217C8 = 0;
s32 D_002217CC = 1;
extern s32 D_002229BC;
extern s32 D_002229C4;
extern s32 D_002229C8;
extern s32 is_multiplayer;
extern Options game_settings;
extern s32 camera_invert_pitch[][10];
extern s32 camera_invert_yaw[][10];
extern Hit collision_hit;
extern f32 angle_add(f32, f32);
extern f32 lerp_float(f32, f32, f32);
extern f32 angle_spring_step(f32, f32 *, f32 *, f32, f32, f32, s32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern s32 hover_ship_move_and_collide(Object *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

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
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* The turn that undoes a set of axes. */
static __inline__ void inverse_of(vu0_q *m, const vu0_q *axes) {
    m[0] = axes[0];
    m[1] = axes[1];
    m[2] = axes[2];
    m[3] = vu0_axis_w();
    vu0_transpose(m, m);
}

static __inline__ f32 kept_x(vu0_q v) {
    vu0_q slot[1];

    slot[0] = v;
    return vu0_read_x(slot[0]);
}

#define dot_acc(a, b, acc) kept_x(vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc))

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q sum[1];

    sum[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(sum[0]);
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* A speed by its own factor for each direction. */
#define SCALE_BY(x, up, down) \
    if ((x) > 0.0f) { \
        (x) *= (up); \
    } else { \
        (x) *= (down); \
    }

/* x between two others. */
static __inline__ f32 kept(f32 x, f32 lo, f32 hi) {
    x = MIN(hi, x);
    x = MAX(lo, x);
    return x;
}

/* Steers a hovering ship by its driver's sticks and buttons: thrust, turn and tilt; returns whether it hit something. speed is read before it
 * is set, as on the disc: its x, y and z are set one after the other, and only its w is left. */
s32 hover_ship_steer(Object *moby) {
    vu0_q inverse[4];
    Vec local;
    vu0_q axes[3];
    vu0_q accel;
    struct { vu0_q q; } speed;
    Vars *vars = moby->pvars;
    Pad *pad = 0;
    f32 limit = 40.0f;
    f32 ahead, side, turn, lift, flip, fwd, t;
    vu0_q now, before, thrust;
    s32 acc;
    s32 moved, index, mode;

    if (D_002229BC != 0) {
        if (D_002217C8 != 0) {
            D_002229C8 = 2;
        } else if (D_002217CC != 0) {
            D_002229C8 = 2;
            D_002229C4 = 2;
        } else {
            D_002229C8 = 0;
        }
    }
    if (vars->vehicle != 0 && vars->vehicle->driver != 0) {
        if (vars->vehicle->driver->f266D != 0) {
            vars->vehicle->flags |= 0x800;
        }
        if (vars->vehicle->driver->f3BA == 0) {
            pad = vars->vehicle->driver->pad;
        }
    }
    turn = 0.0f;
    inverse_of(inverse, moby->axes);
    local.q = vu0_turn4(vars->velocity, inverse);
    before = vu0_to_quad(local.q);
    vars->turn_rate *= 0.9f;
    index = vars->vehicle->driver->player_index;
    mode = game_settings.control_schemes[index];
    side = pad != 0 ? -pad->strafe_axis : 0.0f;
    flip = camera_invert_pitch[mode][index] != 0 ? 1.0f : -1.0f;
    {
        f32 sign = camera_invert_yaw[mode][index] != 0 ? -1.0f : 1.0f;

        vars->vehicle->driver->f2F0 = 0;
        if (mode == 0) {
            sign = 1.0f;
        }
        turn = pad != 0 ? -pad->turn_axis * sign : 0.0f;
    }
    ahead = pad != 0 ? -pad->thrust_axis : 0.0f;
    if (vars->thrust < ahead) {
        vars->thrust = MIN(ahead, vars->thrust + 0.1f);
    } else if (vars->thrust > ahead) {
        vars->thrust = MAX(ahead, vars->thrust - 0.075f);
    }
    lift = 0.0f;
    if (pad != 0) {
        if (pad->buttons & 0x82) {
            lift = 1.0f;
        }
        if (pad->buttons & 0x41) {
            lift -= 1.0f;
        }
        lift = MIN(lift, 1.0f);
        lift = MAX(lift, -1.0f);
    }
    side *= 0.011111111f;
    turn *= 0.0020362176f;
    SCALE_BY(ahead, 0.013888889f, 0.008333334f)
    SCALE_BY(lift, 0.011111111f, 0.011111111f)
    vars->turn_rate = angle_add(vars->turn_rate, turn);
    vars->turn_rate = MIN(vars->turn_rate, 0.17453294f);
    vars->turn_rate = MAX(vars->turn_rate, -0.17453294f);
    moby->rotation[2] = angle_add(moby->rotation[2], vars->turn_rate);
    thrust = vu0_join(vu0_xy_mixed(ahead, side), vu0_z_const(0));
    local.q = 0;
    local.f[2] = moby->rotation[2];
    local.f[1] = vars->pitch;
    euler_basis(axes, local.f);
    accel = vu0_turn_rows_acc(thrust, axes[0], axes[1], axes[2], acc);
    accel = vu0_add_z(accel, vu0_float_x(lift));
    speed.q = vu0_set_x(speed.q, vu0_float_x(dot_acc(axes[0], vars->velocity, acc)));
    speed.q = vu0_set_y(speed.q, vu0_float_x(dot_acc(axes[1], vars->velocity, acc)));
    speed.q = vu0_set_z(speed.q, vu0_float_x(dot_acc(axes[2], vars->velocity, acc)));
    speed.q = vu0_scale_x(speed.q, vu0_const_x(0x3F7AE148));
    speed.q = vu0_scale_y(speed.q, vu0_const_x(0x3F733333));
    speed.q = vu0_scale_z(speed.q, vu0_const_x(0x3F733333));
    vars->velocity = vu0_turn_point(speed.q, axes, accel);
    if (dot(vars->velocity, vars->velocity) > 0.0f) {
        fwd = dot(unit_of(vars->velocity), axes[0]);
    } else {
        fwd = 0.0f;
    }
    if (is_multiplayer == 1) {
        if (fwd < 0.0f) {
            t = lerp_float(12.0f, 24.0f, -fwd);
        } else {
            t = lerp_float(12.0f, 30.0f, fwd);
        }
    } else {
        if (fwd < 0.0f) {
            t = lerp_float(14.0f, 24.0f, -fwd);
        } else {
            t = lerp_float(14.0f, 30.0f, fwd);
        }
    }
    vars->velocity = vector_limit_length(vars->velocity, t * 0.016666668f);
    vars->vehicle->speed = length(vars->velocity);
    vars->vehicle->velocity = vars->velocity;
    moved = hover_ship_move_and_collide(moby);
    local.q = vu0_sum_lo_xyz(vu0_mul(vars->velocity, axes[0]), vu0_ones());
    {
        f32 part = vu0_read_x(local.q) * 2.0f;

        part = MIN(part, 1.0f);
        part = MAX(part, -1.0f);
        fwd = lerp_float(0.5f, 1.0f, part);
    }
    {
        f32 first = vars->f208;
        f32 rate = vars->f210;
        f32 lean = first - rate;

        rate = 0.007f;
        turn = -lean * fwd;
        turn = MIN(turn, 0.7f);
        turn = MAX(turn, -0.7f);
        angle_spring_step(turn, &vars->tilt_angle[0], &vars->tilt_velocity[0], rate, 0.2f, 0.020362176f, 0);
    }
    moby->rotation[0] = vars->tilt_angle[0];
    if (pad != 0) {
        f32 pull = pad->pitch_axis * -0.012f;

        vars->pitch += pull * flip;
    }
    vars->pitch = kept(vars->pitch, -limit * 0.017453292f, limit * 0.017453292f);
    moby->rotation[1] = vars->pitch;
    local.q = vu0_turn4(vars->velocity, inverse);
    turn = vec_x(before);
    turn = (vec_x(local.q) - turn) * 45.0f;
    ahead = 0.008f;
    if (fabs_asm(turn) <= 0.001f) {
        ahead = 0.00080000004f;
    }
    angle_spring_step(turn, &vars->tilt_angle[1], &vars->tilt_velocity[1], ahead, 0.2f, 0.029088823f, 0);
    vars->tilt_angle[1] = MIN(vars->tilt_angle[1], 0.55f);
    vars->tilt_angle[1] = MAX(vars->tilt_angle[1], -0.5f);
    moby->rotation[1] = angle_add(moby->rotation[1], vars->tilt_angle[1]);
    {
    struct { vu0_q q; } start, end;

    start.q = moby->position;
    end.q = vu0_sub_xyz(start.q, vu0_pack(vu0_xy_zero(), vu0_zw_const(0x40A00000)));
    vars->vehicle->has_ground_below = 1;
    if (coll_test_line(&start.q, &end.q, 2, moby, 0)) {
        vu0_q *hit = &collision_hit.position;

        vars->ground_height = vu0_lane_z(*hit);
        if (vars->f1D6 != 0 || (((Object **)hit)[-2] != 0 && ((Object **)hit)[-2]->class_id == 0x1981)) {
            vars->vehicle->has_ground_below = 0;
        }
    }
    }
    return moved;
}
