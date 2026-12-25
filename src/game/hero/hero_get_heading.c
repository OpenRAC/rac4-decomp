/* cflags: -mvu0-use-vf0-vf6 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

typedef struct {
    u8 pad000[0xB0];
    f32 angle[4];
    u8 pad0C0[0x250 - 0xC0];
    vu0_q ground;
} Player;

extern f32 math_atan2(f32, f32);

/* The turns by m; the second has ACC in HI (vu0_turn4_row_hi). */
#define turn_hi(v, m, acc) __extension__({ \
    vu0_q v_ = (v), x_ = m[0], y_ = m[1], z_ = m[2], w_ = m[3]; \
    vu0_turn4_row_hi(v_, x_, y_, z_, w_, acc); \
})

#define turn(v, m, acc) __extension__({ \
    vu0_q v_ = (v), x_ = m[0], y_ = m[1], z_ = m[2], w_ = m[3]; \
    vu0_turn4_row(v_, x_, y_, z_, w_, acc); \
})

/* The sine and cosine that the VU0 program at 0xC60 leaves in x and y. */
#define split(lanes, sine, cosine) \
    sc[0] = vec_x(lanes); \
    sc[1] = vec_x(__builtin_prot3w(lanes)); \
    sine = sc[0]; \
    cosine = sc[1]

/* The rows of the matrix that turns about x, y and z; cx_sz declares the product cx * sz. */
#define set_rows(m, cx_sz) { \
    f32 sxsy = sx * sy, cxsy = cx * sy; \
    { \
        vu0_q xy = vu0_quad_floats(cy * cz, cy * sz); \
        (m)[0] = vu0_join(xy, vu0_z_and_zero(-sy)); \
    } \
    { \
        f32 czsxsy = cz * sxsy; \
        cx_sz = cx * sz; \
        vu0_q xy = vu0_quad_floats(czsxsy - cxsz, cx * cz + sxsy * sz); \
        (m)[1] = vu0_join(xy, vu0_z_and_zero(cy * sx)); \
    } \
    { \
        vu0_q xy = vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz); \
        (m)[2] = vu0_join(xy, vu0_z_and_zero(cx * cy)); \
    } \
    vu0_store_unit(&(m)[3]); \
}

static __inline__ vu0_q kept(vu0_q v) {
    vu0_q r[1];

    r[0] = v;
    return r[0];
}

static __inline__ s32 is_tilted(vu0_q v) {
    s32 tilted = 0;

    if (vec_x(v) != 0.0f || vec_y(v) != 0.0f) {
        tilted = 1;
    }
    return (u8)tilted;
}

/* The direction (cosine, sine, 0) from the lanes of one angle. */
static __inline__ vu0_q direction(vu0_q lanes) {
    f32 pair[2];

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(pair[1], pair[0]), vu0_pair_const_q(0, 0));
}

/* The direction of angle 0, and the matrix of the three angles in m. */
static __inline__ vu0_q facing(vu0_q start, vu0_q *m, const f32 *angle) {
    s32 vf15;

    start = vu0_set_xyz(start, direction(vu0_call_c60(0.0f, vf15)));
    {
        f32 sc[2];
        vu0_q lanes;
        f32 sx, cx, sy, cy, sz, cz;

        lanes = vu0_call_c60(angle[0], vf15);
        split(lanes, sx, cx);
        lanes = vu0_call_c60(angle[1], vf15);
        split(lanes, sy, cy);
        lanes = vu0_call_c60(angle[2], vf15);
        split(lanes, sz, cz);
        set_rows(m, f32 cxsz);
    }
    return start;
}

static __inline__ void set_turn(vu0_q *m, const f32 *angle) {
    s32 vf15, acc;
    f32 sc[2];
    vu0_q lanes;
    f32 sx, cx, sy, cy, sz, cz;

    lanes = vu0_c60_acc(angle[0], vf15, acc);
    split(lanes, sx, cx);
    lanes = vu0_c60_acc(angle[1], vf15, acc);
    split(lanes, sy, cy);
    lanes = vu0_c60_acc(angle[2], vf15, acc);
    split(lanes, sz, cz);
    set_rows(m, f32 cxsz);
}

/* The heading of the player: the direction that its angles face, turned level first when the ground under it is tilted.
 * heading is read before it is set, as on the disc: only its w is left. */
f32 hero_get_heading(Player *player) {
    vu0_q m[4];
    vu0_q heading;
    vu0_q forward;
    vu0_q level;
    s32 acc, vf15;

    heading = facing(heading, m, player->angle);
    forward = kept(turn(heading, m, acc));
    level = player->ground;
    heading = forward;
    if (is_tilted(level)) {
        s32 acc_hi;
        f32 yaw[4];
        f32 tilt[4];
        vu0_q ground;

        ground = player->ground;
        qzero_r(yaw);
        qzero_r(tilt);
        yaw[2] = -math_atan2(vec_x(ground), vec_y(ground));
        set_turn(m, yaw);
        heading = kept(turn_hi(forward, m, acc_hi));
        ground = kept(turn_hi(ground, m, acc_hi));
        tilt[1] = -math_atan2(vec_z(ground), vec_z(ground));
        {
            f32 sc[2];
            f32 sx, cx, sy, cy, sz, cz;
            vu0_q x = vu0_call_c60(tilt[0], vf15);
            vu0_q y = vu0_call_c60(tilt[1], vf15);
            vu0_q z = vu0_call_c60(tilt[2], vf15);

            split(x, sx, cx);
            split(y, sy, cy);
            split(z, sz, cz);
            set_rows(m, f32 cxsz);
        }
        heading = kept(turn(heading, m, acc));
        yaw[2] = -yaw[2];
        {
            f32 sc[2];
            f32 sx, cx, sy, cy, sz, cz;
            vu0_q x = vu0_c60_acc(yaw[0], vf15, acc);
            vu0_q y = vu0_c60_acc(yaw[1], vf15, acc);
            vu0_q z = vu0_c60_acc(yaw[2], vf15, acc);

            split(x, sx, cx);
            split(y, sy, cy);
            split(z, sz, cz);
            /* FAKEMATCH: a pin; cx * sz (2 references, life 19) and yaw[2] (5 references, life 95) have the same priority in
             * local-alloc, which then gives $f19 to yaw[2], the one that is set first. */
            set_rows(m, register f32 cxsz __asm__("$f19"));
        }
        heading = kept(turn(heading, m, acc));
    }
    return math_atan2(vec_x(heading), vec_y(heading));
}
