/* cflags: -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_07.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xC0 - 0x20];
    vu0_q basis[3];
    vu0_q angles;
} Moby;

typedef struct {
    vu0_q anchor;
    vu0_q pivot;
    f32 rest[4];
    f32 tilt[3];
    f32 speed[3];
    f32 spring[3];
    f32 drag[3];
    f32 limit[3];
    f32 weight[3];
    f32 kick[3];
    f32 phase[3];
    f32 rate[3];
    f32 swing[3];
    u8 padA8[0xC0 - 0xA8];
    u8 timers[10];
} Sway;

typedef struct {
    u8 pad000[0xA0];
    vu0_q position;
    u8 pad0B0[0x2EC - 0xB0];
    Moby *ground;
    s32 grounded;
} Player;

extern Player *hero_list[];
extern void *libc_memset(void *, s32, s32);
extern s32 timer_tick_byte(u8 *);
extern f32 math_sin(f32);
extern f32 angle_add_pal(f32, f32);
extern void *moby_pvar_header_word08(Moby *);
extern vu0_q moby_inverse_rotate_vector(Moby *, vu0_q, s32);
extern void joint_set_turn_between_angles(void *, vu0_q, vu0_q *, vu0_q *);
extern vu0_q moby_gravity_move_point(Moby *, vu0_q, f32);

/* Turns three angles into three rows. */
static __inline__ void euler_rows(vu0_q *rows, const f32 *angle) {
    f32 sc[2];
    vu0_q lanes, xy;
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = vu0_c60_free_acc(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_c60_free_acc(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_c60_free_acc(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    xy = vu0_quad_floats(cy * cz, cy * sz);
    rows[0] = vu0_join(xy, vu0_z_and_zero(-sy));
    xy = vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz);
    rows[1] = vu0_join(xy, vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    rows[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
}

/* The rows of an object from three angles. */
static __inline__ void euler_object(Moby *moby, const f32 *angle) {
    f32 sc[2];
    vu0_q lanes, xy;
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = vu0_c60_free_acc(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_c60_free_acc(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_c60_free_acc(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    xy = vu0_quad_floats(cy * cz, cy * sz);
    moby->basis[0] = vu0_join(xy, vu0_z_and_zero(-sy));
    xy = vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz);
    moby->basis[1] = vu0_join(xy, vu0_z_and_zero(cy * sx));
    xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz);
    moby->basis[2] = vu0_join(xy, vu0_z_and_zero(cx * cy));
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

/* A value kept between -limit and limit. */
static __inline__ f32 clamped(f32 value, f32 limit) {
    value = value > limit ? limit : value;
    return value < -limit ? -limit : value;
}

/* out = the way from b to a. */
static __inline__ void set_from(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q from = *b;
    vu0_q to = *a;

    *out = vu0_sub_xyz(to, from);
}

/* Updates a swaying object: a damped spring that the players on it, or a given point, push, and a sine wobble. It tilts the
 * object about its pivot, sinks it and hands the movement on to what stands on it. */
void moby_sway_update(Moby *moby, Sway *sway, const vu0_q *point) {
    vu0_q old_angles[1];
    f32 push[4];
    f32 wobble[4];
    vu0_f4 tilt;
    vu0_q rows[3];
    vu0_q *basis;
    vu0_q old_position;
    vu0_q position;
    vu0_q offset, turned;
    void *carried;
    s32 i;
    s32 n;

    old_position = moby->position;
    old_angles[0] = moby->angles;
    libc_memset(push, 0, 16);
    for (i = 0; i < 10; i++) {
        Player *player = hero_list[i];

        if (player == NULL) {
            timer_tick_byte(&sway->timers[i]);
        } else if (point != NULL || (player->ground == moby && player->grounded >= 2)) {
            const vu0_q *place = &moby->position;

            if (point != NULL) {
                set_from(&offset, point, place);
            } else {
                set_from(&offset, &player->position, place);
            }
            offset = moby_inverse_rotate_vector(moby, offset, 0);
            offset = vu0_sub_xyz(offset, sway->pivot);
            push[0] += -vec_y(offset) * sway->weight[0];
            push[1] += vec_x(offset) * sway->weight[1];
            push[2] -= sway->weight[2];
            if (sway->timers[i] == 0) {
                s32 k;

                for (k = 0; k < 3; k++) {
                    sway->speed[k] += push[k] * sway->kick[k];
                }
                sway->timers[i] = 8;
            }
        }
    }
    for (n = 0; n < 3; n++) {
        sway->speed[n] += sway->spring[n] * (push[n] - sway->tilt[n]);
        sway->speed[n] -= sway->drag[n] * sway->speed[n];
        sway->tilt[n] += sway->speed[n];
        sway->phase[n] = angle_add_pal(sway->phase[n], sway->rate[n]);
        wobble[n] = sway->swing[n] * math_sin(sway->phase[n]);
    }
    tilt.z = 0.0f;
    tilt.w = 0.0f;
    tilt.x = clamped(sway->tilt[0] + wobble[0], sway->limit[0]);
    tilt.y = clamped(sway->tilt[1] + wobble[1], sway->limit[1]);
    basis = moby->basis;
    euler_rows(rows, &tilt.x);
    euler_object(moby, sway->rest);
    turn_rows(basis, basis, rows);
    position = moby->position;
    turned = vu0_turn(vu0_add_z(sway->pivot, vu0_load_x(wobble[2])), moby->basis);
    moby->position = vu0_add_xyz(position, vu0_sub_xyz(sway->anchor, vu0_add_xyz(turned, position)));
    moby->position = moby_gravity_move_point(moby, moby->position, clamped(-sway->tilt[2], sway->limit[2]));
    carried = moby_pvar_header_word08(moby);
    if (carried != NULL) {
        joint_set_turn_between_angles(carried, vu0_sub_xyz(moby->position, old_position), old_angles, &moby->angles);
    }
}
