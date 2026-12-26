/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0xF0];
    u8 charge_frames;
} Vars;

typedef struct {
    vu0_q bounding_sphere, position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern vu0_q D_L00_0022CAC0;
extern u8 charging_weapon_first_strip[];
extern u8 charging_weapon_second_strip[];
extern u8 charging_weapon_third_strip[];
extern void charging_weapon_strip_draw(Moby *, void *, s32, vu0_q *, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void charging_weapon_beam_draw(Moby *, vu0_q *, f32, vu0_q, f32);
extern void charging_weapon_glow_draw(Moby *, vu0_q *, vu0_q, f32, f32);
extern void matrix_normalize_rows_weapons(vu0_q *);
extern void matrix_rotate_rows_by_quat(vu0_q *, const vu0_q *, vu0_q);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;
    vu0_q *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* The quaternion of a turn around a unit axis. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 angle) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    return vu0_sub_y_w(vu0_scale_xyz(axis, lanes), vu0_clear(), lanes);
}

/* A frame turned around its second axis and moved to a point. */
static __inline__ void tilt(vu0_q *out, const vu0_q *in, f32 angle, const vu0_q *pos) {
    matrix_rotate_rows_by_quat(out, in, axis_quat(in[1], angle));
    matrix_normalize_rows_weapons(out);
    out[3] = *pos;
}

/* Draws the parts of a charging weapon, tilted a little and brighter the longer it has charged. */
void charging_weapon_draw(Moby *moby) {
    vu0_q m[4];
    Vars *vars = moby->vars;
    s32 full;
    f32 fade, glow;
    vu0_q dir;

    tilt(m, moby->basis, 0.06981317f, &moby->position);
    full = 6;
    if (vars->charge_frames <= full) {
        fade = (f32)vars->charge_frames / (f32)full;
    } else {
        fade = 1.0f;
    }
    glow = vars->charge_frames / 12.0f;
    dir = unit_of(vu0_sub_xyz(moby->position, D_L00_0022CAC0));
    charging_weapon_strip_draw(moby, charging_weapon_first_strip, 6, m, 5.0f, 0.6f, glow, fade, 2.0f, 1.5f, 1.0f, 0x39, 0, 0x70ED, 0x2752, 16);
    charging_weapon_strip_draw(moby, charging_weapon_second_strip, 4, m, 5.0f, 0.4f, glow, fade, -3.0f, 1.5f, 1.0f, 0x43, 0, 0x70ED, 0x2752, 16);
    charging_weapon_strip_draw(moby, charging_weapon_third_strip, 4, m, 7.0f, 0.4f, glow, fade, -1.0f, 1.5f, 1.0f, 0x43, 0, 0x70ED, 0x2752, 8);
    charging_weapon_beam_draw(moby, m, glow, dir, fade);
    charging_weapon_glow_draw(moby, m, dir, glow, glow);
}
