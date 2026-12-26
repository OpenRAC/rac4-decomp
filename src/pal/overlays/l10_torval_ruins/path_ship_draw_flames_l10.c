/* cflags: @divpad -mvu0-use-vf0-vf11 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_10.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

/* What drives the ship: two side flames with a strength and two angles each. */
typedef struct {
    u8 pad000[0x450];
    u8 side_flames_on;
    u8 pad451;
    u8 strength[2];
    f32 pitch[2];
    f32 roll[2];
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x32 - 0x20];
    s16 range;
    u8 pad34[0xAC - 0x34];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q rows[3];
} Moby;

extern vu0_q path_ship_flame_origin_offsets[];
extern vu0_q path_ship_nozzle_offsets[];
vu0_q *path_ship_flame_origin_offsets_ptr = path_ship_flame_origin_offsets;
vu0_q *path_ship_nozzle_offsets_ptr = path_ship_nozzle_offsets;
extern s32 game_frame_count;
extern s32 D_002227A8;
extern s32 effect_sphere_is_visible(void *, const vu0_q *, f32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern s32 moby_get_scaled_joint_matrix(void *, s32, vu0_q *);
extern s32 color_mix_pal(s32, s32, f32);
extern void tube_draw(s32 *, vu0_q *, s32, s32, s32, s32, f32);
extern void draw_sphere(void *, vu0_q *, s32, f32, u32, s32, s32, f32, f32);

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The three rows of a turn about x, y and z. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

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
    m[3] = vu0_unit_r();
}

/* One flame layer: a matrix with its two sides and its length scaled, its end at the nozzle. */
static __inline__ void flame_rows(vu0_q *out, const vu0_q *m, f32 side, f32 length) {
    vu0_q a = m[0], b = m[1], c = m[2], d = m[3];

    c = vu0_scale_xyz(c, vu0_float_x(length));
    a = vu0_scale_xyz(a, vu0_float_x(side));
    b = vu0_scale_xyz(b, vu0_float_x(side));
    d = vu0_sub_xyz(d, c);
    out[0] = a;
    out[1] = b;
    out[3] = d;
    out[2] = c;
}

/* Draws the four flame layers behind the ship. */
static __inline__ void draw_layers(Moby *moby, f32 scroll, f32 side_mul, f32 len_mul, f32 alpha_mul) {
    vu0_q m[4];
    vu0_q q[4];
    vu0_q nozzle[1];
    vu0_q *layer;
    const vu0_q *rows = moby->rows;
    f32 age, side, length;
    vu0_q a, b, c, d, x, y, z, first;
    s32 acc;
    s32 i, color, alpha, lo;

    moby_get_scaled_joint_matrix(moby, 0, m);
    layer = q;
    first = m[0];
    m[0] = vu0_scale_xyz(m[2], vu0_const_x(0xBF800000));
    m[2] = first;
    a = m[0];
    b = m[1];
    c = m[2];
    d = m[3];
    x = rows[0];
    y = rows[1];
    z = rows[2];
    m[0] = vu0_turn_clear(a, x, y, z, acc);
    m[1] = vu0_turn_clear(b, x, y, z, acc);
    m[2] = vu0_turn_clear(c, x, y, z, acc);
    m[3] = vu0_turn_clear(d, x, y, z, acc);
    m[3] = vu0_add_xyz(m[3], moby->position);
    nozzle[0] = vu0_turn4(*path_ship_nozzle_offsets_ptr, m);
    m[3] = vu0_add_xyz(m[3], nozzle[0]);
    for (i = 0; i < 4; i++) {
        f32 shift;

        age = (f32)((game_frame_count + i * 4) % 17) / 17.0f;
        age *= age;
        side = ((0.1f - 0.3f) * age + 0.3f) * side_mul;
        length = (2.0f - 0.25f) * age * len_mul + 0.25f;
        color = color_mix_pal(0xC0804020, 0xC0804020, age);
        lo = color & 0xFFFFFF;
        alpha = (s32)((f32)((u32)(color & 0xFF000000) >> 24) * alpha_mul);
        color = lo | (alpha << 24);
        shift = scroll;
        shift += age;
        flame_rows(q, m, side, length);
        tube_draw(&D_002227A8, layer, 0x15, color, 5, 1, shift);
    }
}

/* Draws the four flame layers behind the ship and, while they are on, its two side flames. */
void path_ship_draw_flames_l10(Moby *moby) {
    vu0_q pos;
    Vars *vars;
    f32 scroll, side_scale, length_scale, alpha_scale;

    pos = vu0_turn_point(*path_ship_flame_origin_offsets_ptr, moby->rows, moby->position);
    if (effect_sphere_is_visible(&D_002227A8, &pos, (f32)moby->range, 4.0f) == -1) {
        return;
    }
    scroll = (f32)(game_frame_count % 5) / 5.0f;
    side_scale = lerp_float_pal(0.75f, 1.0f, 1.0f);
    length_scale = lerp_float_pal(0.0f, 1.0f, 1.0f);
    alpha_scale = lerp_float_pal(0.5f, 1.0f, 1.0f);
    draw_layers(moby, scroll, side_scale, length_scale, alpha_scale);
    vars = moby->vars;
    if (vars != 0 && vars->side_flames_on != 0) {
        s32 i;
        u32 where = (u32)moby->rows;
        const vu0_q *rows = (const vu0_q *)where;
        f32 angle[4];
        vu0_q base[4];
        vu0_q out[4];

        base[0] = vu0_scale_xyz(rows[2], vu0_const_x(0x3FA00000));
        base[1] = vu0_scale_xyz(rows[1], vu0_const_x(0x3FC00000));
        base[2] = vu0_scale_xyz(rows[0], vu0_const_x(0x40000000));
        base[3] = moby->position;
        for (i = 0; i < 2; i++) {
            if (vars->strength[i] != 0) {
                s32 strength = vars->strength[i];
                s32 color;
                s32 acc;
                vu0_q x, y, z, w;

                angle[0] = vars->roll[i];
                angle[1] = vars->pitch[i];
                angle[2] = 0.0f;
                euler_basis(out, angle);
                x = base[0];
                y = base[1];
                z = base[2];
                w = base[3];
                out[0] = vu0_turn4_row(out[0], x, y, z, w, acc);
                out[1] = vu0_turn4_row(out[1], x, y, z, w, acc);
                out[2] = vu0_turn4_row(out[2], x, y, z, w, acc);
                out[3] = vu0_turn4_row(out[3], x, y, z, w, acc);
                color = color_mix_pal(0x80000000, 0xFFFF4040, (f32)strength / 50.0f);
                draw_sphere(&D_002227A8, out, 0x42, (f32)(game_frame_count % 17) / 17.0f + (f32)i * 0.2f, color, 5, 0, 0.3f, 1.5f);
            }
        }
    }
}
