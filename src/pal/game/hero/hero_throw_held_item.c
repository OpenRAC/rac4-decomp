/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x40];
    vu0_q velocity;
    u8 pad50[0x10];
    f32 fall;
    s32 f64;
    u8 pad68[0x76 - 0x68];
    s16 f76;
} ThrownItemVars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 flags;
    u8 pad36[0x6A - 0x36];
    s16 state_frames;
    u8 pad6C[0xAC - 0x6C];
    ThrownItemVars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    u8 pad0000[0x1C4];
    f32 f1C4;
    u8 pad01C8[0x218 - 0x1C8];
    f32 wall_distance;
    u8 pad021C[4];
    f32 f220;
    u8 f224;
    u8 pad0225[0x370 - 0x225];
    s32 state_frames;
    u8 pad0374[0x1854 - 0x374];
    f32 yaw;
    f32 pitch;
    u8 pad185C[0x1AE0 - 0x185C];
    s32 view_mode;
    u8 pad1AE4[0x2180 - 0x1AE4];
    u8 trail[0x170];
    Moby *item;
    u8 pad22F4[0x230A - 0x22F4];
    u8 thrown;
    u8 pad230B[0x25C4 - 0x230B];
    f32 time_scale;
    u8 pad25C8[4];
    s32 state;
    u8 pad25D0[0x2CE0 - 0x25D0];
    f32 angle[4];
    u8 pad2CF0[0x2E50 - 0x2CF0];
    s16 dash_tap_window;
    u8 pad2E52[0x2ECE - 0x2E52];
    u8 crouch_throwing;
    u8 pad2ECF[0x2EE8 - 0x2ECF];
    s32 carried_moby;
    u8 pad2EEC[4];
    Moby *body;
} Hero;

typedef struct {
    s32 value;
} Setting;

typedef struct {
    f32 value;
} Rate;

extern f32 angle_add_pal(f32, f32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void matrix_get_euler_angles_pal(vu0_q *, f32 *);
extern void func_004799F8(Moby *, u8 *);
extern void afterimage_add(u8 *, s32, s32, f32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern s32 func_0051BF70(Hero *, Moby *);
extern void hero_restore_current_weapon(Hero *, s32);
extern void hero_get_point_ahead(Hero *, vu0_q *, vu0_q *, f32);
extern Rate seconds_per_frame;
Setting throw_yaw_offset_degrees = { 7 };
Setting throw_pitch_offset_degrees = { 3 };
extern s32 D_00222010[2];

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

static __inline__ void multiply(vu0_q *out, const vu0_q *m, const vu0_q *a) {
    vu0_q x = m[0], y = m[1], z = m[2];
    vu0_q p = a[0], q = a[1], r = a[2];
    s32 acc;

    out[0] = vu0_turn_row(x, p, q, r, acc);
    out[1] = vu0_turn_row(y, p, q, r, acc);
    out[2] = vu0_turn_row(z, p, q, r, acc);
}

/* Throws the item in the hand: along the aim of the camera or straight ahead of the hero, turned the same way, with its
 * trail started when the hero is close to the ground. */
void hero_throw_held_item(Hero *hero) {
    s32 is_aimed;
    Moby *item;
    ThrownItemVars *vars;
    vu0_q *velocity;

    if (hero->thrown != 0) {
        return;
    }
    hero->dash_tap_window = 0;
    if (hero->carried_moby != 0) {
        hero_restore_current_weapon(hero, 0);
    }
    if (hero->view_mode == 2) {
        is_aimed = 1;
    } else {
        is_aimed = 0;
    }
    if (hero->state == 1 || hero->state == 0x1D || hero->crouch_throwing != 0) {
        is_aimed = hero->state_frames >= 18;
    }
    if (is_aimed) {
        hero->yaw = angle_add_pal(hero->angle[2], throw_yaw_offset_degrees.value * 0.017453292f);
        hero->pitch = angle_add_pal(-hero->angle[1], throw_pitch_offset_degrees.value * 0.017453292f);
    }
    item = hero->item;
    if (func_0051BF70(hero, item) != 0) {
        f32 angle[4];
        vu0_q spin[3];

        hero->thrown = 1;
        item->state = 10;
        item->state_frames = 0;
        vars = item->vars;
        if (hero->wall_distance < 1.2f && hero->f220 > 0.6632251f && hero->f224 == 0) {
            vars->f76 = 1;
        }
        velocity = &vars->velocity;
        qzero_r(velocity);
        if (!is_aimed) {
            hero_get_point_ahead(hero, velocity, velocity, 1.0f);
        } else {
            *velocity = vector_from_angles_pal(D_00222010, 1.0f, hero->yaw, hero->pitch);
        }
        qzero_r(angle);
        euler_basis(spin, angle);
        if (is_aimed) {
            vu0_q aim[3];

            angle[0] = hero->angle[0];
            angle[1] = hero->angle[1];
            angle[2] = hero->angle[2];
            euler_basis(aim, angle);
            multiply(spin, spin, aim);
        } else {
            multiply(spin, spin, hero->body->basis);
        }
        matrix_get_euler_angles_pal(spin, item->angle);
        item->flags &= 0xFEFF;
        vars->fall = seconds_per_frame.value * 23.0f * hero->time_scale;
        vars->f64 = 0;
        if (hero->f1C4 < seconds_per_frame.value * 20.0f * hero->time_scale) {
            func_004799F8(item, hero->trail);
            afterimage_add(hero->trail, 0x30, 3, 0.0f);
            afterimage_add(hero->trail, 0x17, 5, 0.0f);
        }
        moby_set_anim(item, 6, 4, 0.0f);
    }
}
