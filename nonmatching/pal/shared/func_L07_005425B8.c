/* cflags: -ffast-math @divpad -mvu0-use-vf0-vf6 */
/* PAL near miss. BYTES 387/1692 (123 words differ).
 * Check: python3 tools/check_func.py --version pal func_L07_005425B8 nonmatching/pal/shared/func_L07_005425B8.c --diff */
#include "common.h"
#include "vu0.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec4;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xC0 - 0x20];
    vu0_q basis[3];
    vu0_q angle;
} Moby;

typedef struct {
    u8 pad000[0xA0];
    vu0_q position;
    u8 pad0B0[0x2EC - 0xB0];
    Moby *ground;
    s32 airTime;
} Hero;

typedef struct {
    vu0_q anchor;
    vu0_q pivot;
    f32 heading[4];
    f32 offset[3];
    f32 speed[3];
    f32 pull[3];
    f32 drag[3];
    f32 limit[3];
    f32 weight[3];
    f32 kick[3];
    f32 phase[3];
    f32 rate[3];
    f32 swell[3];
    u8 padA8[0xC0 - 0xA8];
    u8 contact[10];
} Sway;

extern void *func_0011A518(void *, s32, u32);
extern s32 func_00453D80(u8 *);
extern f32 func_00454158(f32);
extern f32 func_00454328(f32, f32);
extern vu0_q func_0047B378(Moby *, vu0_q, s32);
extern void *func_00478908(Moby *);
extern void func_L01_0059DF50(void *, vu0_q, vu0_q *, vu0_q *);
extern vu0_q func_L01_005A3878(Moby *, vu0_q, f32);
extern Hero *D_003367B8[];

static __inline__ f32 clamp(f32 x, f32 low, f32 high) {
    x = x > high ? high : x;
    return x < low ? low : x;
}

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The rows of a turn about x, y and z. */
static __inline__ void euler_basis(vu0_q *m0, vu0_q *m1, vu0_q *m2, const f32 *angle) {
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
    *m0 = make_row(cy * cz, cy * sz, -sy);
    *m1 = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    *m2 = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Turns three rows by three others. */
static __inline__ void turn_rows(vu0_q *out, vu0_q a, vu0_q b, vu0_q c, const vu0_q *by) {
    vu0_q x = by[0], y = by[1], z = by[2];
    s32 acc;

    out[0] = vu0_turn_row(a, x, y, z, acc);
    out[1] = vu0_turn_row(b, x, y, z, acc);
    out[2] = vu0_turn_row(c, x, y, z, acc);
}

/* From one place to another. */
static __inline__ vu0_q way_to(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

/* Lets a floating platform rock under the weight of the heroes on it, or of a hit. */
void func_L07_005425B8(Moby *moby, Sway *sway, vu0_q *hit) {
    Vec4 oldAngle;
    Vec4 push;
    f32 turn[4];
    Vec4 angle;
    vu0_q rows[3];
    vu0_q start;
    vu0_q x, y, z;
    vu0_q pivot;
    void *carrier;
    s32 i, j;

    start = moby->position;
    oldAngle.q = moby->angle;
    func_0011A518(&push, 0, 16);
    for (i = 0; i < 10; i++) {
        Hero *hero = D_003367B8[i];

        if (hero == NULL) {
            func_00453D80(&sway->contact[i]);
        } else if (hit != NULL || (hero->ground == moby && hero->airTime >= 2)) {
            vu0_q way;
            vu0_q *from = &moby->position;

            if (hit != NULL) {
                way = way_to(*from, *hit);
            } else {
                way = way_to(*from, hero->position);
            }
            way = func_0047B378(moby, way, 0);
            way = way_to(sway->pivot, way);
            push.f[0] += -vec_y(way) * sway->weight[0];
            push.f[1] += vec_x(way) * sway->weight[1];
            push.f[2] -= sway->weight[2];
            if (sway->contact[i] == 0) {
                s32 k;

                for (k = 0; k < 3; k++) {
                    sway->speed[k] += push.f[k] * sway->kick[k];
                }
                sway->contact[i] = 8;
            }
        }
    }
    for (j = 0; j < 3; j++) {
        sway->speed[j] += sway->pull[j] * (push.f[j] - sway->offset[j]);
        sway->speed[j] -= sway->drag[j] * sway->speed[j];
        sway->offset[j] += sway->speed[j];
        sway->phase[j] = func_00454328(sway->phase[j], sway->rate[j]);
        turn[j] = sway->swell[j] * func_00454158(sway->phase[j]);
    }
    angle.f[0] = clamp(sway->offset[0] + turn[0], -sway->limit[0], sway->limit[0]);
    angle.f[1] = clamp(sway->offset[1] + turn[1], -sway->limit[1], sway->limit[1]);
    angle.f[2] = 0.0f;
    angle.f[3] = 0.0f;
    euler_basis(&rows[0], &rows[1], &rows[2], angle.f);
    x = rows[0];
    y = rows[1];
    z = rows[2];
    euler_basis(&moby->basis[0], &moby->basis[1], &moby->basis[2], sway->heading);
    turn_rows(moby->basis, x, y, z, moby->basis);
    pivot = sway->pivot;
    pivot = vu0_add_z(pivot, vu0_from_float(turn[2]));
    pivot = vu0_turn(pivot, moby->basis);
    pivot = vu0_add_xyz(pivot, moby->position);
    moby->position = vu0_add_xyz(moby->position, vu0_sub_xyz(sway->anchor, pivot));
    moby->position = func_L01_005A3878(moby, moby->position, clamp(-sway->offset[2], -sway->limit[2], sway->limit[2]));
    carrier = func_00478908(moby);
    if (carrier != NULL) {
        func_L01_0059DF50(carrier, vu0_sub_xyz(moby->position, start), &oldAngle.q, &moby->angle);
    }
}
