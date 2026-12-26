/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    s32 joint;
    s32 layer;
    f32 limits[4];
} Joint;

typedef struct {
    u8 pad00[0x8];
    s32 count;
    Joint *joints;
    u8 pad10[0x1C - 0x10];
    f32 facing;
    f32 reach;
    s32 delay;
    f32 recoil;
    f32 distance;
} Settings;

typedef struct {
    u8 pad00[0x60];
    vu0_q angles;
    u8 pad70[0x80 - 0x70];
} Layer;

typedef struct {
    u8 pad000[0x50];
    vu0_q look;
    s32 seen;
    u8 pad064[0x164 - 0x64];
    s16 period;
    u8 pad166[0x16D - 0x166];
    u8 waits;
    u8 pad16E[0x170 - 0x16E];
    void *body;
    Settings *settings;
    u8 pad178[0x17C - 0x178];
    s32 driven;
    u8 pad180[0x1C0 - 0x180];
    s32 delay;
    s32 recoil;
    u8 pad1C8[0x1D0 - 0x1C8];
    void *driver;
    u8 pad1D4[0x1E0 - 0x1D4];
    Layer layers[0x17];
    vu0_q target;
    u8 padD70[0xDD0 - 0xD70];
    vu0_q muzzle;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x69 - 0x21];
    u8 mode;
    u8 pad6A[0xC0 - 0x6A];
    vu0_q basis[3];
    u8 padF0[0xF8 - 0xF0];
    f32 angle;
} Moby;

extern f32 angle_add(f32, f32);
extern s32 timer_tick(s32 *);
extern f32 math_atan2(f32, f32);
extern void moby_joint_world_position(void *, s32, vu0_q *);
extern void matrix_get_euler_angles(vu0_q *, vu0_q *);
extern void rig_joint_angles_clamp(Moby *, Vars *, Joint *, vu0_q *);
extern s32 spawn_wave_is_finished(void *);
extern void moby_set_mode_level(Moby *, s32);
extern void joint_layer_update(void *, Layer *, s32, f32, f32);
extern s32 func_L01_005A2F40(Moby *, vu0_q *);

/* Turns joint by joint through the three angles into three rows. */
static __inline__ void euler_rows(vu0_q *rows, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes, xy;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = sx = vec_x(lanes);
    sc[1] = cx = vec_x(__builtin_prot3w(lanes));
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = sy = vec_x(lanes);
    sc[1] = cy = vec_x(__builtin_prot3w(lanes));
    sxsy = sx * sy;
    cxsy = cx * sy;
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = sz = vec_x(lanes);
    sc[1] = cz = vec_x(__builtin_prot3w(lanes));
    rows[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    rows[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    rows[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* out = the rows of v, each turned by m. */
static __inline__ void turn_rows(vu0_q *out, const vu0_q *m, const vu0_q *v) {
    vu0_q x = m[0], y = m[1], z = m[2];
    vu0_q a = v[0], b = v[1], c = v[2];
    s32 acc;

    out[0] = vu0_turn_row(a, x, y, z, acc);
    out[1] = vu0_turn_row(b, x, y, z, acc);
    out[2] = vu0_turn_row(c, x, y, z, acc);
}

/* The direction of an angle in the ground plane; its w is the one of flat. */
static __inline__ vu0_q heading(f32 angle) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_pack(vu0_pair_floats(pair[1], pair[0]), vu0_pair_const(0, 0));
}
/* The length of a vector in the ground plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Whether two directions are further apart than a limit allows. */
static __inline__ s32 outside(vu0_q a, vu0_q b, const Settings *settings) {
    s32 result = 1;

    if (!(vu0_stored_x(vu0_sum_xy(vu0_mul(a, b))) < settings->reach)) {
        result = 0;
    }
    return result;
}

/* Counts down to the next aim and never lets the wait fall under the delay. */
static __inline__ void wait_again(Vars *vars, const Settings *settings) {
    timer_tick(&vars->delay);
    if (vars->delay < settings->delay) {
        vars->delay = settings->delay;
    }
}

/* Turns the joints of a rig towards its target, pulled back while a shot recoils. Without a target, or with one outside the
 * allowed angle, the joints go back to rest. flat is read before it is set, as on the disc: only its w is left. */
void rig_joints_aim(Moby *moby, Vars *vars) {
    vu0_f4 angles;
    vu0_q turn[3];
    vu0_q joint[3];
    vu0_q body[3];
    vu0_q unit;
    vu0_q base;
    vu0_q flat;
    vu0_q dir;
    vu0_q to_aim;
    vu0_q aim_dir;
    vu0_q aim;
    vu0_q away;
    Settings *settings = vars->settings;
    Joint *entry;
    Layer *layer;
    s32 i;
    f32 distance;
    f32 pull;
    f32 reach;

    if (settings->count == 0) {
        return;
    }
    dir = vu0_set_xyz(flat, heading(angle_add(moby->angle, settings->facing)));
    base = vu0_turn(vars->muzzle, moby->basis);
    base = vu0_add_xyz(base, moby->position);
    to_aim = vars->target;
    to_aim = vu0_sub_xyz(to_aim, base);
    unit = vu0_set_z(to_aim, vu0_const_x(0));
    vu0_normalize(&unit);
    aim_dir = unit;
    if (moby->state < 2 || vars->period == 0 || (vars->waits != 0 && moby->state < 3)
        || (vars->recoil <= 0 && (moby->mode == 3 || vars->seen == 0 || func_L01_005A2F40(moby, &vars->look) == 0
            || (u8)outside(aim_dir, dir, settings)))) {
        wait_again(vars, settings);
        entry = settings->joints;
        for (i = 0; i < settings->count; i++) {
            layer = &vars->layers[entry->layer];
            qzero(&layer->angles);
            joint_layer_update(vars->body, layer, entry->joint, 0.03f, 0.3f);
            entry++;
        }
        return;
    }
    if (moby->mode == 3) {
        wait_again(vars, settings);
    } else if (timer_tick(&vars->delay) != 0 && moby->mode != 2
               && (vars->driven == 0 || vars->driver == NULL || spawn_wave_is_finished(vars->driver) != 0 || moby->state == 4)) {
        moby_set_mode_level(moby, 2);
    }
    distance = length_xy(to_aim);
    if (distance < settings->recoil * 0.5f + settings->distance) {
        pull = settings->distance - distance;
    } else {
        pull = settings->recoil * -0.5f;
    }
    if (vars->recoil > 0) {
        reach = (f32)vars->recoil / (f32)vars->period;
        reach = pull + settings->recoil * (1.0f - reach);
    } else {
        reach = pull;
    }
    aim = vu0_scale_xyz(aim_dir, vu0_float_x(reach));
    vu0_transpose3(body, moby->basis);
    qzero_r(&angles);
    aim = vu0_add_xyz(aim, vars->target);
    entry = settings->joints;
    for (i = 0; i < settings->count; i++) {
        layer = &vars->layers[entry->layer];
        moby_joint_world_position(vars->body, entry->joint, &base);
        away = vu0_sub_xyz(aim, base);
        angles.y = -math_atan2(length_xy(away), vec_z(away));
        angles.z = math_atan2(vec_x(away), vec_y(away));
        euler_rows(turn, &angles.x);
        turn_rows(joint, body, turn);
        matrix_get_euler_angles(joint, &layer->angles);
        rig_joint_angles_clamp(moby, vars, entry, &layer->angles);
        joint_layer_update(vars->body, layer, entry->joint, 0.03f, 0.3f);
        entry++;
    }
}
