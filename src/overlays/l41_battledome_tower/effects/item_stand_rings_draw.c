/* cflags: @divpad -fno-gcse -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    s32 color;
} Entry;

/* What the shield effect of a moby is made of: whom it is on, its age and how long it still lasts. */
typedef struct {
    s32 item_slot;
    u8 pad04[0x14 - 0x04];
    s32 taker_id;
    f32 age;
    f32 frames_left;
    u8 pad20[0x24 - 0x20];
    f32 axis[3];
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q rows[3];
} Moby;

typedef struct {
    u8 pad00[0x2EF0];
    Moby *moby;
} Hero;

extern s32 draw_camera;
extern s32 item_stand_is_empty(Moby *);
extern s32 item_stand_get_weapon_id(s32);
extern Entry *item_stand_style_find(s32);
extern Hero *hero_find_by_uid(s32);
extern f32 math_atan2(f32, f32);
extern void tube_draw(s32 *, vu0_q *, s32, s32, s32, s32, f32);

/* The length of the x and y parts of a vector. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* The squared length of a vector. */
static __inline__ f32 squared(vu0_q v) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xyz(vu0_mul(v, v), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* A matrix row, 0 in w. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* A vector of three floats. */
static __inline__ vu0_q load_vec(const f32 *v) {
    vu0_q xy = vu0_load_pair(v[0], v[1]);
    vu0_q zw = vu0_load_pair(v[2], 0);

    return vu0_join(xy, zw);
}

/* The three rows of a turn about x, y and z. */
static __inline__ void euler_basis(vu0_q *m, f32 x, f32 y, f32 z) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = vu0_call_c60(x, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(y, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(z, vf15);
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

/* A vector turned into the direction of an axis; without an axis it stays as it is. */
static __inline__ vu0_q turned_towards(vu0_q v, const f32 *axis) {
    vu0_q way = load_vec(axis);

    if (0.0f < squared(way)) {
        f32 angle[3];
        vu0_q m[3];

        angle[0] = 0.0f;
        angle[1] = math_atan2(vec_z(way), flat_length(way));
        angle[2] = math_atan2(vec_x(way), vec_y(way));
        euler_basis(m, angle[0], angle[1], angle[2]);
        return vu0_turn(v, m);
    }
    return v;
}

/* A vector from its two halves. */
static __inline__ vu0_q from_pairs(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Draws five rings of the effect left by a taken item, around the player who took it (or the
   stand), and counts down its time. Does nothing for an empty stand. */
void item_stand_rings_draw(Moby *moby) {
    vu0_q m[4];
    vu0_q offset;
    vu0_q widen;
    Vars *vars = moby->vars;
    Hero *hero;
    vu0_q *basis_rows;
    u32 where;
    s32 color;
    s32 i, rgb, strength;

    if (item_stand_is_empty(moby) != 0) {
        return;
    }
    if (0.0f < vars->frames_left) {
        color = item_stand_style_find(item_stand_get_weapon_id(vars->item_slot))->color;
        color = (color & 0xFFFFFF) | 0x75000000;
        hero = hero_find_by_uid(vars->taker_id);
        offset = from_pairs(vu0_xy_const(0, 0), vu0_z_const(0x3F800000));
        where = (u32)moby->rows;
        basis_rows = (vu0_q *)where;
        m[0] = basis_rows[0];
        m[1] = basis_rows[1];
        m[2] = basis_rows[2];
        vu0_store_unit(&m[3]);
        offset = turned_towards(offset, vars->axis);
        if (hero != 0) {
            m[3] = vu0_add_xyz(hero->moby->position, offset);
        } else {
            m[3] = vu0_add_xyz(moby->position, offset);
        }
        widen = vu0_const_x(0x3FC00000);
        m[0] = vu0_scale_xyz(m[0], widen);
        m[1] = vu0_scale_xyz(m[1], widen);
        m[2] = vu0_scale_xyz(m[2], vu0_const_x(0xC0800000));
        {
            vu0_q q[4];
            vu0_q *ring;

            i = 0;
            ring = q;
            strength = color >> 24;
            rgb = color & 0xFFFFFF;
            for (; i < 5; i++) {
                f32 t;
                f32 alpha;

                q[0] = m[0];
                q[1] = m[1];
                q[2] = m[2];
                q[3] = m[3];
                t = vars->age;
                if (t < 0.0f) {
                    t += 30.0f;
                }
                t += (f32)i * 10.0f;
                if (30.0f < t) {
                    t -= 30.0f;
                }
                t /= 30.0f;
                q[0] = vu0_scale_xyz(q[0], vu0_float_x(t * 2.0f));
                q[1] = vu0_scale_xyz(q[1], vu0_float_x(t * 2.0f));
                q[3] = vu0_add_z(q[3], vu0_float_x(-t));
                alpha = (f32)strength * ((1.5f - t) * (vars->frames_left / 30.0f));
                tube_draw(&draw_camera, ring, 0x2B, ((s32)alpha << 24) | rgb, 6, 0, 4.0f);
            }
        }
        vars->frames_left -= 1.0f;
        vars->age += 1.0f;
        if (30.0f < vars->age) {
            vars->age = 0.0f;
        }
    }
}
