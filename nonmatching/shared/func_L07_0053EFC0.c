/* Not matching yet: SIZE ours 1680 / disc 1692 (tools/try_func.py func_L07_0053EFC0 --diff). Not part of the build. */
/* cflags: -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"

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

extern Player *D_00362AB8[];
extern void *func_0011A518(void *, s32, s32);
extern s32 func_00453568(u8 *);
extern f32 func_00453940(f32);
extern f32 func_00453B10(f32, f32);
extern void *func_00477FE0(Moby *);
extern vu0_q func_0047AA40(Moby *, vu0_q, s32);
extern void func_L01_00599C28(void *, vu0_q, vu0_q *, vu0_q *);
extern vu0_q func_L01_0059F500(Moby *, vu0_q, f32);

/* Turns three angles into three rows. */
static __inline__ void euler_rows(vu0_q *rows, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes;
    f32 sx, cx, sy, cy, sz, cz, a, b;

    lanes = vu0_call_c60(angle[0], vf15);
    sx = sc[0] = vec_x(lanes);
    cx = sc[1] = vec_y(lanes);
    lanes = vu0_call_c60(angle[1], vf15);
    sy = sc[0] = vec_x(lanes);
    cy = sc[1] = vec_y(lanes);
    lanes = vu0_call_c60(angle[2], vf15);
    sz = sc[0] = vec_x(lanes);
    cz = sc[1] = vec_y(lanes);
    a = sx * sy;
    b = cx * sy;
    rows[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    rows[1] = vu0_join(vu0_quad_floats(cz * (a) - cx * sz, cx * cz + a * sz), vu0_z_and_zero(cy * sx));
    rows[2] = vu0_join(vu0_quad_floats(b * cz + sx * sz, -cz * sx + b * sz), vu0_z_and_zero(cx * cy));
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

static __inline__ s32 stands_on(const Player *player, const Moby *moby) {
    if (player->ground == moby && player->grounded >= 2) {
        return 1;
    }
    return 0;
}
static __inline__ void set_difference(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

/* Updates a swaying object: a damped spring that the players on it, or a given point, push, and a sine wobble. It tilts the
 * object about its pivot, sinks it and hands the movement on to what stands on it. */
void func_L07_0053EFC0(Moby *moby, Sway *sway, const vu0_q *point) {
    vu0_q old_angles[1];
    f32 push[4];
    f32 wobble[4];
    vu0_f4 tilt;
    vu0_q rows[3];
    vu0_q old_position;
    vu0_q position;
    vu0_q offset;
    void *carried;
    s32 i;
    s32 n;

    old_position = moby->position;
    old_angles[0] = moby->angles;
    func_0011A518(push, 0, 16);
    for (i = 0; i < 10; i++) {
        Player *player = D_00362AB8[i];

        if (player == NULL) {
            func_00453568(&sway->timers[i]);
        } else if (point != NULL || (player->ground == moby && player->grounded >= 2)) {
            if (point != NULL) {
                set_difference(&offset, point, &moby->position);
            } else {
                set_difference(&offset, &player->position, &moby->position);
            }
            offset = func_0047AA40(moby, offset, 0);
            offset = vu0_sub_xyz(offset, sway->pivot);
            push[0] += -vec_y(offset) * sway->weight[0];
            push[1] += vec_x(offset) * sway->weight[1];
            push[2] -= sway->weight[2];
            if (sway->timers[i] == 0) {
                s32 k;

                for (k = 0; k < 3; k++) {
                    sway->speed[k] += push[k] * sway->kick[k];
                }
                sway->timers[i] = 10;
            }
        }
    }
    for (n = 0; n < 3; n++) {
        sway->speed[n] += sway->spring[n] * (push[n] - sway->tilt[n]);
        sway->speed[n] -= sway->drag[n] * sway->speed[n];
        sway->tilt[n] += sway->speed[n];
        sway->phase[n] = func_00453B10(sway->phase[n], sway->rate[n]);
        wobble[n] = sway->swing[n] * func_00453940(sway->phase[n]);
    }
    tilt.z = 0.0f;
    tilt.w = 0.0f;
    tilt.x = clamped(sway->tilt[0] + wobble[0], sway->limit[0]);
    tilt.y = clamped(sway->tilt[1] + wobble[1], sway->limit[1]);
    euler_rows(rows, &tilt.x);
    euler_rows(moby->basis, sway->rest);
    turn_rows(moby->basis, moby->basis, rows);
    position = moby->position;
    offset = vu0_turn(vu0_add_z(sway->pivot, vu0_load_x(wobble[2])), moby->basis);
    offset = vu0_add_xyz(offset, position);
    moby->position = vu0_add_xyz(position, vu0_sub_xyz(sway->anchor, offset));
    {
        moby->position = func_L01_0059F500(moby, moby->position, clamped(-sway->tilt[2], sway->limit[2]));
    }
    carried = func_00477FE0(moby);
    if (carried != NULL) {
        func_L01_00599C28(carried, vu0_sub_xyz(moby->position, old_position), old_angles, &moby->angles);
    }
}
