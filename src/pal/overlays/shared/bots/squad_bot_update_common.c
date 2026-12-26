/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "vu0_axis.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x44];
    f32 f44;
    f32 f48;
    u8 pad4C[0x14];
    f32 turn[4] __attribute__((aligned(16)));
    u8 pad70[0x10];
} Joint;

typedef struct {
    u8 pad000[0x158];
    f32 f158;
    u8 pad15C[0x24];
    f32 f180;
    u8 pad184[0x18];
    f32 f19C;
    u8 pad1A0[0x310];
    Joint joints[3];
    u8 pad630[0x10];
    vu0_q spin_rotation;
    u8 pad650[0x21];
    u8 byte_timer;
    u8 slot;
    u8 pad673;
    u8 weapon;
    u8 pad675[0xE];
    u8 f683;
    u8 pad684[0x1C];
    s16 timers[8];
    u8 pad6B0[0x14];
    Moby *cover;
    Moby *gun;
    Moby *f6CC;
    Moby *f6D0;
    u8 pad6D4[8];
    s32 f6DC;
    vu0_q goal;
    u8 pad6F0[0x48];
    s32 sound;
    u8 pad73C[0x10];
    f32 spin_angle;
    f32 f750;
    u8 pad754[0xC];
    f32 hover_height;
} Vars;

typedef struct {
    u8 pad00[0x10];
    s32 collision;
    u8 pad14[0x10];
    f32 scale;
} Class;

struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    Class *class_;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x31];
    u8 f67;
    u8 pad68[2];
    u16 state_frames;
    u8 pad6C[4];
    f32 scale;
    u8 pad74[0x24];
    s32 collision;
    u8 pad9C[0x10];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q axes[3];
};

typedef struct {
    s32 f0;
    s32 flags;
} Motion;

typedef struct {
    u8 pad0000[0xA0];
    vu0_q pos;
    u8 pad00B0[0x2524];
    s32 state_type;
} Hero;

typedef struct {
    u8 pad00[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *moby;
} Sound;

typedef struct {
    vu0_q position;
    vu0_q rotation;
    u8 pad20[0x450];
} View;

extern s32 game_frame_count[1];
extern Hero *current_hero;
extern s32 D_00221318;
extern s32 draw_callbacks;
extern View cameras[];

extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern s32 timer_tick_pal(s32 *);
extern s32 timer_tick_short(s16 *);
extern s32 timer_tick_byte(void *);
extern f32 math_sin(f32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern Sound *sound_from_handle(s16);
extern f32 lerp_float_pal(f32, f32, f32);
extern f32 func_00476080(f32 *, f32, f32);
extern Motion *moby_get_motion_vars_pal(Moby *);
extern void moby_attach_to_joint(Moby *, Moby *, s32, s32);
extern s32 moby_get_action_pal(Moby *);
extern s32 moby_get_jump_state_pal(Moby *);
extern void moby_motion_update(Moby *);
extern s32 func_004892E0(Moby *);
extern void sound_keep_playing_on_moby(s32 *, Moby *, s32);
extern void sound_stop_handle(s32);
extern vu0_q squad_bot_get_muzzle_position(Moby *, s32);
extern vu0_q squad_bot_get_aim_direction(Moby *);
extern void squad_bot_draw_order_icons(Moby *);
extern void squad_bot_draw_thruster_flames(Moby *);
extern void squad_bot_spawn_hover_dust(Moby *);
extern void int_move_toward(s32 *, s32, s32);
extern void joint_layer_update(Moby *, Joint *, s32, f32, f32);
extern s32 func_L01_005B94C8(Moby *);

#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

#define dot_a(a, b, acc) vu0_stored_x(vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc))

/* Copies a vector. */
static __inline__ void copy_to(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* The length of v. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q from, vu0_q to) {
    return length(vu0_sub_xyz(to, from));
}

/* The length of v on the ground. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* The square of the distance between two points on the ground. */
static __inline__ f32 flat_square(vu0_q from, vu0_q to) {
    vu0_q v = vu0_sub_xyz(to, from);

    return vu0_stored_x(vu0_sum_xy(vu0_mul(v, v)));
}

/* Takes a vector off another one. */
static __inline__ void take_off(vu0_q *v, const vu0_q *by) {
    *v = vu0_sub_xyz(*v, *by);
}

/* The distance of a point from the way between two others. */
static __inline__ f32 way_distance(const vu0_q *point, const vu0_q *from, const vu0_q *to) {
    vu0_q diff;
    vu0_q along;
    vu0_q rel;
    s32 acc;
    f32 part, whole;

    diff = *to;
    take_off(&diff, from);
    copy_to(&along, &diff);
    rel = vu0_sub_xyz(*point, *from);
    part = dot_a(rel, along, acc);
    whole = dot_a(along, along, acc);

    if (part <= 0.0f) {
        return length(rel);
    }
    if (whole <= part) {
        return distance(*point, *to);
    }
    return distance(vu0_add_xyz(*from, vu0_scale_xyz(along, vu0_float_x(part / whole))), *point);
}

/* The way from one point to another. */
static __inline__ vu0_q way_from(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

/* The bearing of v on the ground. */
static __inline__ f32 heading(vu0_q v) {
    return math_atan2_pal(vec_x(v), vec_y(v));
}

/* The bearing of a point from another one. */
static __inline__ f32 heading_to(vu0_q from, vu0_q to) {
    return math_atan2_pal(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* A quadword from its two halves. */
static __inline__ vu0_q pack(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* One row of a matrix. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The three rows of the turn by the angles in a vector, the other way round. */
static __inline__ void euler_basis(vu0_q *m, vu0_q turn) {
    f32 angle[4] __attribute__((aligned(16)));
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    *(vu0_q *)angle = turn;
    lanes = vu0_call_c60(angle[0], vf15);
    cx = vec_x(__builtin_prot3w(lanes));
    sc[0] = vec_x(lanes);
    sc[1] = cx;
    sx = sc[0];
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
    m[0] = make_row(cy * cz, cz * sxsy + cx * sz, -cxsy * cz + sx * sz);
    m[1] = make_row(-cy * sz, cx * cz - sxsy * sz, cz * sx + cxsy * sz);
    m[2] = make_row(sy, -cy * sx, cx * cy);
}

/* Turns the axes of an object by another three. */
static __inline__ void turn_axes(vu0_q *axes, const vu0_q *by) {
    vu0_q a = by[0], b = by[1], c = by[2];
    vu0_q x = axes[0], y = axes[1], z = axes[2];
    s32 acc;

    axes[0] = vu0_turn_row(a, x, y, z, acc);
    axes[1] = vu0_turn_row(b, x, y, z, acc);
    axes[2] = vu0_turn_row(c, x, y, z, acc);
}

/* Stops the sound of an object. */
static __inline__ void stop_sound(s32 *handle, Moby *moby) {
    Sound *sound = sound_from_handle(*handle);

    if (sound != 0 && moby == sound->moby && sound->f10 != 0) {
        sound_stop_handle(*handle);
        *handle = -1;
    }
}

/* A number, but at most a limit. */
static __inline__ f32 at_most(f32 x, f32 limit) {
    return x > limit ? limit : x;
}

/* A number, but at least a limit. */
static __inline__ f32 at_least(f32 x, f32 limit) {
    return x < limit ? limit : x;
}

/* The part that one number is of another. */
static __inline__ f32 part_of(s32 value, f32 whole) {
    return value / whole;
}

/* The number that lies a part of the way from one to another. */
static __inline__ f32 between(f32 first, f32 last, f32 part) {
    return part * 0.1f + first;
}

/* The angle of a direction above the ground, up being negative. */
typedef struct {
    f32 angle;
} Lean;

/* Runs what a fighter does in every state: its timers, the turn of its head and arms towards its goal, the hovering, the
 * two weapons in its hands, its sound and the fading in front of the camera. */
void squad_bot_update_common(Moby *moby) {
    Vars *vars = moby->vars;
    s32 alpha;
    s32 near;
    f32 low[1];

    timer_tick_pal(&vars->f6DC);
    timer_tick_short(&vars->timers[7]);
    timer_tick_short(&vars->timers[0]);
    timer_tick_short(&vars->timers[1]);
    timer_tick_short(&vars->timers[2]);
    timer_tick_short(&vars->timers[3]);
    timer_tick_short(&vars->timers[4]);
    timer_tick_short(&vars->timers[5]);
    timer_tick_short(&vars->timers[6]);
    timer_tick_byte(&vars->byte_timer);
    moby->state_frames++;
    if (vars->timers[2] > 0 && moby->f31 != 0) {
        callback_list_append_pal(&D_00221318, squad_bot_draw_order_icons, moby);
    }
    if (moby->state != 0x16) {
        if (func_L01_005B94C8(moby) == 2 && !moby_get_action_pal(moby) && !moby_get_jump_state_pal(moby) && vars->weapon != 1 && vars->gun != 0) {
            vu0_q dir = squad_bot_get_aim_direction(moby);
            f32 pitch, yaw;
            Lean lean;

            pitch = -math_atan2_pal(flat_length(way_from(squad_bot_get_muzzle_position(moby, 0), vars->goal)),
                                   vec_z(way_from(squad_bot_get_muzzle_position(moby, 0), vars->goal)));
            lean.angle = -math_atan2_pal(flat_length(dir), vec_z(dir));
            pitch -= lean.angle;
            pitch += vars->joints[2].f44 * 2.0f;
            yaw = angle_sub_pal(heading_to(moby->pos, vars->goal), heading(dir)) + vars->joints[2].f48;
            pitch = MIN(pitch, 0.43633232f);
            pitch = MAX(pitch, -0.78539819f);
            pitch *= 0.5f;
            yaw = at_least(at_most(yaw, 0.78539819f), -0.78539819f);
            vars->joints[1].turn[1] = pitch;
            vars->joints[0].turn[1] = pitch;
            vars->joints[2].turn[1] = pitch;
            vars->joints[2].turn[2] = yaw;
        } else {
            *(vu0_q *)vars->joints[2].turn = *(vu0_q *)vars->joints[0].turn = *(vu0_q *)vars->joints[1].turn = 0;
        }
        low[0] = 0.0f;
        vars->spin_angle = angle_add_pal(vars->spin_angle,
                                   lerp_float_pal(0.09424779f, 0.50265485f, at_least(MIN(vars->f19C / vars->f180, 1.0f), low[0])));
        vars->spin_rotation = vu0_axis_quat_of(2, vars->spin_angle);
        vars->hover_height = between(
            low[0], 0.1f, (math_sin(part_of((game_frame_count[0] - vars->slot * 30) % 100, 100.0f) * 6.2831855f - 3.1415927f) + 1.0f) * 0.5f);
        moby->pos = vu0_add_z(moby->pos, vu0_float_x(vars->hover_height));
        joint_layer_update(moby, &vars->joints[1], 2, 0.0432f, 0.43200004f);
        joint_layer_update(moby, &vars->joints[0], 3, 0.0432f, 0.43200004f);
        joint_layer_update(moby, &vars->joints[2], 4, 0.0432f, 0.43200004f);
    }
    if (vars->f683 >= 5) {
        moby_attach_to_joint(moby, vars->f6D0, 5, 0);
    }
    if (current_hero->state_type == 15 || moby->state == 0x16) {
        moby->collision = 0;
    } else {
        moby->collision = moby->class_->collision;
        if (moby_get_action_pal(moby) == 13) {
            vars->f158 = 0.25f;
        } else {
            vars->f158 = 1.2f;
        }
    }
    moby_motion_update(moby);
    if (vars->cover != 0 && (vars->cover->f67 == 0 || vars->cover->state == 0xFE || vars->cover->state == 0xFD)) {
        vars->cover = 0;
    }
    if (vars->gun != 0) {
        moby_attach_to_joint(moby, vars->gun, 0, 0);
        if (vars->weapon >= 8 && vars->weapon <= 10) {
            vars->gun->pos = vu0_add_xyz(vars->gun->pos, vu0_scale_xyz(vars->gun->axes[1], vu0_lit_x(0.2f)));
        } else if (vars->weapon == 1) {
            if (moby->state == 0x12 || vars->f750 > 0.0f) {
                vu0_q turn, offset, moved;
                vu0_q m[3];

                func_00476080(&vars->f750, moby->state == 0x12 && moby->f67 != 0 ? 1.0f : 0.0f, 0.11538461f);
                turn = pack(vu0_xy_const(0x3D99999A, 0x3E4CCCCD), vu0_z_const(0xBE800000));
                offset = pack(vu0_xy_const(0x3DCCCCCD, 0x3ECCCCCD), vu0_z_const(0));
                vars->gun->scale = vars->gun->class_->scale * lerp_float_pal(1.0f, 2.5f, vars->f750);
                moved = vu0_w_axis();
                euler_basis(m, vu0_scale_xyz(turn, vu0_load_x(vars->f750)));
                turn_axes(vars->gun->axes, m);
                moved = vu0_turn_xyz_onto(moved, vu0_scale_xyz(offset, vu0_load_x(vars->f750)), vars->gun->axes);
                vars->gun->pos = vu0_add_xyz(vars->gun->pos, moved);
            }
        }
    }
    if (vars->f6CC != 0) {
        moby_attach_to_joint(moby, vars->f6CC, 1, 0);
    }
    if (vars->weapon >= 8 && vars->weapon <= 9) {
        vars->gun->mode_flags &= 0xFFFD;
    }
    if (!func_004892E0(moby) && moby_get_motion_vars_pal(moby) != 0 && !(moby_get_motion_vars_pal(moby)->flags & 0x100) && moby->state != 0x19) {
        if (vars->sound == -1) {
            sound_keep_playing_on_moby(&vars->sound, moby, 13);
        }
        if (moby->f31 != 0) {
            callback_list_append_pal(&draw_callbacks, squad_bot_draw_thruster_flames, moby);
            squad_bot_spawn_hover_dust(moby);
        }
    } else if (vars->sound != -1) {
        stop_sound(&vars->sound, moby);
        vars->sound = -1;
    }
    near = 0;
    if (way_distance(&moby->pos, &current_hero->pos, &cameras[0].position) < 0.0f) {
        near = flat_square(cameras[0].position, moby->pos) < flat_square(cameras[0].position, current_hero->pos);
    }
    alpha = moby->alpha;
    if (near) {
        int_move_toward(&alpha, 0x80, 0);
    } else {
        int_move_toward(&alpha, 0x80, 0);
    }
    moby->alpha = alpha;
    if (alpha < 0x80) {
        moby->mode_flags |= 0x800;
    } else {
        moby->mode_flags &= 0xF7FF;
    }
    if (vars->gun != 0) {
        vars->gun->alpha = alpha;
        if (alpha < 0x80) {
            vars->gun->mode_flags |= 0x800;
        } else {
            vars->gun->mode_flags &= 0xF7FF;
        }
    }
}
