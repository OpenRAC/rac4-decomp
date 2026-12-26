/* cflags: @divpad -mvu0-use-vf0-vf7 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0xC];
    u8 fC;
} Shape;

typedef struct Moby {
    vu0_q bounding_sphere;
    vu0_q position;
    u8 state;
    u8 pad21[3];
    Shape *class_data;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x48 - 0x36];
    s32 f48;
    u8 pad4C[8];
    u8 anim_id;
    u8 anim_flags;
    u8 pad56[0xA8 - 0x56];
    void (*update_function)(struct Moby *);
    u8 padAC[0xBC - 0xAC];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
    f32 rotation[4];
} Moby;

typedef struct {
    vu0_q f0;
    vu0_q f10;
} View;

typedef struct {
    vu0_q place;
    f32 angle[4];
} Pose;

typedef struct {
    u8 pad00[0x80];
    Pose f80;
} Item;

typedef struct {
    u8 pad0000[0x190];
    vu0_q f190;
    u8 pad01A0[0x1B4 - 0x1A0];
    f32 f1B4;
    u8 pad01B8[0x38C - 0x1B8];
    s32 anim_layer_frames;
    u8 pad0390[0x590 - 0x390];
    vu0_q f590[3];
    vu0_q gun_forward;
    vu0_q f5D0;
    u8 pad05E0[0x660 - 0x5E0];
    vu0_q hand_matrix[4];
    u8 pad06A0[0x1930 - 0x6A0];
    vu0_q held_item_quat;
    u8 pad1940[0x10];
    vu0_q view_position;
    u8 pad1960[0x10];
    vu0_q f1970[3];
    vu0_q eye_position;
    u8 pad19B0[0x1A80 - 0x19B0];
    vu0_q aim_point;
    u8 pad1A90[0x1AE0 - 0x1A90];
    s32 view_mode;
    f32 f1AE4;
    f32 weapon_pullback;
    f32 f1AEC;
    f32 weapon_bob_phase;
    f32 weapon_bob_rate;
    u8 pad1AF8[0x1B10 - 0x1AF8];
    vu0_q f1B10[4];
    vu0_q f1B50[4];
    u8 pad1B90[0x22F0 - 0x1B90];
    Moby *weapon_moby;
    Moby *second_weapon_moby;
    u8 pad22F8[0x2318 - 0x22F8];
    s32 weapon_id;
    u8 pad231C[0x25C4 - 0x231C];
    f32 time_scale;
    u8 pad25C8[4];
    s32 state;
    u8 pad25D0[0x2663 - 0x25D0];
    u8 weapons_disabled;
    u8 pad2664[0x266D - 0x2664];
    u8 is_local;
    u8 pad266E[0x2EE8 - 0x266E];
    Moby *carried_moby;
    u8 pad2EEC[4];
    Moby *own_moby;
    u8 pad2EF4[8];
    View *view;
    u8 pad2F00[0x10];
    s32 player_index;
} Player;

extern s32 D_00172174[];
extern s32 game_frame_count;

typedef struct {
    f32 value;
} Rate;

extern Rate seconds_per_frame;
extern Rate seconds_per_frame_squared;
extern s32 is_multiplayer;
extern u8 D_002204C4[8];
extern f32 hero_held_weapon_sway_rates[2];
extern Moby *D_0023EB58[];
extern vu0_q coll_hit_point[];
extern Pose carried_hand_pose;

extern f32 math_sin(f32);
extern f32 angle_add(f32, f32);
extern void moby_update_bounds(Moby *);
extern void moby_set_anim_flags(Moby *, s32, s32, s32, f32);
extern f32 math_approach(f32 *, f32, f32);
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern void matrix_get_euler_angles(vu0_q *, void *);
extern void hero_cancel_weapon_action(Player *);
extern s32 hero_peek_weapon_event(Player *, s32, s32, s32);
extern s32 func_00525190(Player *);
extern Item *weapon_def_get(s32, s32);
extern s32 coll_line_if_near(View *, vu0_q *, s32, Moby *, s32);
extern s32 hero_weapon_is_usable(Player *, s32);
extern void hero_held_moby_set_drawn(Player *, Moby *);

/* Runs the update of an object in the player's hand, or only notes that it was left out. */
static __inline__ void run(Player *p, Moby *moby) {
    D_002204C4[7] = 0;
    if (D_002204C4[2] == 0 || (p->player_index & 7) == (game_frame_count & 7) || p->is_local != 0 || hero_peek_weapon_event(p, 0, 1, 0) != 0 ||
        hero_weapon_is_usable(p, 0) != 0 || moby->class_id == 0x18DF)
        moby->update_function(moby);
    else
        D_002204C4[7] = 1;
    if (D_002204C4[7] != 0) {
        if (p->anim_layer_frames >= 21)
            hero_cancel_weapon_action(p);
        if (moby->anim_flags & 2) {
            if (moby->anim_id != 1 && moby->class_data->fC >= 2)
                moby_set_anim_flags(moby, 1, 2, 0, 0.0f);
            else if (is_multiplayer == 1)
                moby->f48 = 0;
        }
    }
}

/* Returns a rate in degrees per second as radians per frame, scaled by time. */
static __inline__ f32 sway(f32 rate, f32 time) {
    f32 degree = 0.017453292f;

    return rate * degree * seconds_per_frame.value * time;
}

/* Returns a per-second rate scaled to one frame and by time. */
static __inline__ f32 speed(f32 rate, f32 time) {
    return seconds_per_frame.value * rate * time;
}

/* Returns a per-second-squared rate scaled to one frame and by time. */
static __inline__ f32 accel(f32 rate, f32 time) {
    return seconds_per_frame_squared.value * rate * time;
}

/* Adds an offset to a point. */
static __inline__ void move_by(vu0_q *point, vu0_q offset) {
    *point = vu0_add_xyz(*point, offset);
}

/* Builds the three axis rows of a rotation from three Euler angles. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes, xy;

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
    m[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    m[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    m[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* Returns the vector of four numbers. */
static __inline__ vu0_q make(f32 x, f32 y, f32 z, f32 w) {
    return vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

/* The quaternion of three angles. */
static __inline__ vu0_q euler_quat(const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q a, b, c;
    f32 sx, cx, sy, cy, sz, cz;
    f32 sxcz, cxsz, cxcz, sxsz;

    a = vu0_c60_free_acc(angle[0] * 0.5f, vf15);
    b = vu0_c60_free_acc(angle[1] * 0.5f, vf15);
    c = vu0_c60_free_acc(angle[2] * 0.5f, vf15);
    sc[0] = vec_x(a);
    sc[1] = vec_x(__builtin_prot3w(a));
    sx = sc[0];
    cx = sc[1];
    sc[0] = vec_x(b);
    sc[1] = vec_x(__builtin_prot3w(b));
    sy = sc[0];
    cy = sc[1];
    sc[0] = vec_x(c);
    sc[1] = vec_x(__builtin_prot3w(c));
    sz = sc[0];
    cz = sc[1];
    cxsz = cx * sz;
    sxcz = sx * cz;
    cxcz = cx * cz;
    sxsz = sx * sz;
    return make(cy * sxcz - sy * cxsz, cy * sxsz + sy * cxcz, cy * cxsz - sy * sxcz, -(cy * cxcz + sy * sxsz));
}

/* The rows of one matrix turned by another one. */
static __inline__ void turn_rows(vu0_q *out, const vu0_q *rows, const vu0_q *m) {
    vu0_q x = m[0], y = m[1], z = m[2];
    vu0_q a, b, c;
    s32 acc;

    a = vu0_turn_row(rows[0], x, y, z, acc);
    b = vu0_turn_row(rows[1], x, y, z, acc);
    c = vu0_turn_row(rows[2], x, y, z, acc);
    out[0] = a;
    out[1] = b;
    out[2] = c;
}

/* Copies three matrix rows. */
static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

/* Copies the three orientation rows of one moby to another. */
static __inline__ void copy_axes(Moby *to, const Moby *from) {
    to->basis[0] = from->basis[0];
    to->basis[1] = from->basis[1];
    to->basis[2] = from->basis[2];
}

/* Stores a point transformed by a matrix. */
static __inline__ void turn_point(vu0_q *out, vu0_q v, const vu0_q *m) {
    vu0_q turned[1];

    turned[0] = vu0_turn4(v, m);
    *out = turned[0];
}

/* Returns the cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *out = &r;

    *out = v;
    vu0_normalize(out);
    return r;
}

/* Sets the three rows of a matrix. */
static __inline__ void set_axes(vu0_q *m, vu0_q x, vu0_q y, vu0_q z) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
}

/* The upward axis (0, 0, 1). */
static __inline__ vu0_q upward(void) {
    vu0_q saved[1];
    vu0_q up;

    saved[0] = vu0_rotated_axis();
    up = saved[0];
    return vu0_copy(up);
}

/* Returns the distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(a, b);
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(d, d), vu0_ones(), acc), saved));
}

/* Copies three matrix rows and clears their translation parts. */
static __inline__ void copy_matrix(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    vu0_store_axis3(out);
}

/* Puts an object into the player's hand. Without a view it is only updated or taken off the screen; in the view it
 * is held in front of the camera, pushed back by walls, and its matrix is kept for the next step. */
void hero_held_weapon_update(Player *p, Moby *moby, Pose *pose) {
    if (moby == 0)
        return;
    moby->mode_flags |= 0x41;
    if (moby->class_id == 0x23FA) {
        hero_held_moby_set_drawn(p, moby);
        if (p->view_mode != 2 && p->carried_moby == 0)
            moby->mode_flags &= ~0x41;
        if (p->carried_moby == 0)
            return;
    } else if (p->weapon_id == 15) {
        if (p->state == 0x91 || p->state == 0x13 || p->state == 0x14) {
            moby->f31 = 0;
            moby->mode_flags |= 1;
            if (moby->update_function != 0)
                run(p, moby);
            moby_update_bounds(moby);
            return;
        }
        moby->mode_flags &= ~1;
        moby->f31 = 1;
    }
    if (p->view_mode != 2) {
        if (moby->update_function != 0)
            run(p, moby);
        if (p->carried_moby == 0)
            moby->mode_flags &= ~0x41;
        moby_update_bounds(moby);
        return;
    }
    {
        vu0_q m[4];
        vu0_q rows[4];
        vu0_q point;
        f32 drop;
        vu0_q at;

        if (pose == 0)
            pose = &weapon_def_get(p->weapon_id, 0)->f80;
        if (p->carried_moby != 0 && p->state != 0x2B)
            pose = &carried_hand_pose;
        drop = D_00172174[0] == 2 ? 0.1f : 0.15f;
        copy_rows(m, p->f1970);
        m[3] = p->eye_position;
        ((f32 *)&m[3])[3] = 1.0f;
        point = pose->place;
        move_by(&point, vu0_join(vu0_load_xy(p->weapon_pullback, 0.05f), vu0_z_float(-drop)));
        if (p->state == 2) {
            f32 step = p->time_scale;

            /* FAKEMATCH: the disc reads this float between the constant and the compare and keeps it out of the branch's
             * delay slot. reorg.c moves a plain load into the slot, and a load by asm is scheduled before the constant (it
             * needs no unit). The empty asm lands behind the compare and ends reorg's search there; it emits nothing. */
            __asm__("" : "=f"(step) : "0"(step));
            if (p->f1B4 > 0.02f)
                step = sway(hero_held_weapon_sway_rates[1], step);
            else
                step = sway(hero_held_weapon_sway_rates[0], step);
            math_approach(&p->weapon_bob_rate, step, accel(25.132742f, p->time_scale));
            p->weapon_bob_phase = angle_add(p->weapon_bob_phase, p->weapon_bob_rate);
        }
        at = vu0_add_z(point, vu0_float_x(math_sin(p->weapon_bob_phase) * 0.02f));
        turn_point(&moby->position, at, m);
        if (!func_00525190(p))
            move_by(&moby->position, p->f190);
        euler_basis(rows, pose->angle);
        vu0_store_unit(&rows[3]);
        turn_rows(moby->basis, rows, m);
        matrix_get_euler_angles(moby->basis, moby->rotation);
        p->held_item_quat = euler_quat(moby->rotation);
        ((s32 *)moby->basis)[3] = 0;
        ((s32 *)moby->basis)[7] = 0;
        ((s32 *)moby->basis)[11] = 0;
        if (p->weapons_disabled != 0) {
            moby->f31 = 0;
            moby->mode_flags |= 1;
        } else {
            moby->mode_flags &= ~0x41;
        }
        moby_update_bounds(moby);
        if (p->carried_moby != 0) {
            if (moby->anim_id == 3 || moby->anim_id == 4 || moby->anim_id == 5 || moby->anim_id == 10) {
                vu0_q *hand = p->hand_matrix;

                p->carried_moby->position = hand[3];
                copy_rows(p->carried_moby->basis, hand);
            } else {
                p->carried_moby->position = moby->position;
                copy_axes(p->carried_moby, moby);
            }
            if (p->state != 0x2B) {
                p->carried_moby->mode_flags &= ~1;
                p->carried_moby->f31 = 1;
                moby->f31 = 0;
                moby->mode_flags |= 1;
            }
            moby_update_bounds(p->carried_moby);
            moby_update_bounds(moby);
        }
        if (((u8)game_frame_count ^ 1) & 1) {
            f32 size = ((f32 *)&moby->bounding_sphere)[3] * 0.0009765625f;
            f32 near, far;
            vu0_q *axes;
            vu0_q to;

            at = vu0_scale_xyz(moby->bounding_sphere, vu0_float_x(0.0009765625f));
            axes = moby->basis;
            to = vu0_resize_copy(axes[1], size * -1.2f);
            far = near = 0.0f;
            to = vu0_add_xyz(to, at);
            if (coll_line_if_near(p->view, &to, 0, p->own_moby, 0) != 0) {
                Moby *hit = D_0023EB58[0];

                if (hit == 0 || hit->state == 0xFE || hit->state == 0xFD ||
                    (hit->state != 0xFE && (hit->state != 0xFD && hit->class_id != 0x1099)))
                    near = distance(coll_hit_point[0], at);
            }
            if (near > 0.0f || far > 0.0f) {
                f32 width = 1.2f;
                f32 back = p->weapon_pullback - size / width + (far > near ? far : near);

                back = back < 0.0f ? back : 0.0f;
                p->f1AEC = back > -1.5f ? back : -1.5f;
            } else {
                p->f1AEC = 0.0f;
            }
        }
        math_approach_accel(&p->weapon_pullback, &p->f1AE4, p->f1AEC, accel(15.0f, p->time_scale), accel(15.0f, p->time_scale),
                      speed(5.0f, p->time_scale));
        if (p->view_mode == 2) {
            copy_rows(p->f590, m);
            p->gun_forward = m[0];
            p->f5D0 = p->view->f10;
        } else {
            vu0_q *axes;
            vu0_q front, side;

            at = upward();
            axes = p->f590;
            front = unit_of(vu0_sub_xyz(p->aim_point, p->view_position));
            side = unit_of(cross(at, front));
            set_axes(axes, front, side, cross(front, side));
            matrix_get_euler_angles(p->f590, &p->f5D0);
            p->gun_forward = p->f590[0];
        }
        if (moby->update_function != 0)
            run(p, moby);
        if (p->weapon_id == 2 && p->second_weapon_moby != 0)
            run(p, p->second_weapon_moby);
        {
            vu0_q *place = p->f1B10;

            copy_matrix(place, moby->basis);
            place[3] = moby->position;
            if (p->carried_moby != 0) {
                copy_matrix(place, p->carried_moby->basis);
                place[3] = p->carried_moby->position;
            }
            if (p->weapon_id == 2) {
                vu0_q *second = p->f1B50;

                copy_matrix(place, p->weapon_moby->basis);
                place[3] = p->weapon_moby->position;
                copy_matrix(second, p->second_weapon_moby->basis);
                second[3] = p->second_weapon_moby->position;
            }
        }
    }
}
