/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x40];
    vu0_q position;
} Vars;

typedef struct {
    u8 pad00[0x6A];
    u16 timer;
    u8 pad6C[0xAC - 0x6C];
    Vars *vars;
} Moby;

extern u32 color_mix_pal(u32, u32, f32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad_pal(void *, s32);
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    void *texcoords;
} quad_colors;
extern u8 billboard_texture_coords[];
extern vu0_q billboard_corner_offsets[];
extern s32 game_frame_count;

static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Three rows from three angles. */
static __inline__ void euler_rows(vu0_q *m, const f32 *angle) {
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

}

/* Scales the second and the third axis and puts the matrix at a point. */
static __inline__ void place(vu0_q *rows, const vu0_q *m, f32 size, const vu0_q *position) {
    vu0_q scale;

    rows[3] = vu0_unit_r();
    scale = vu0_float_x(size);
    rows[1] = vu0_scale_xyz(m[1], scale);
    rows[2] = vu0_scale_xyz(m[2], scale);
    rows[3] = vu0_set_w(*position, vu0_w_const(0x3F80));
}

/* Stores a vector turned by four rows. */
static __inline__ void turn_to(vu0_q *to, const vu0_q *v, const vu0_q *m) {
    vu0_q out[1];
    s32 acc;

    out[0] = vu0_turn4_row(*v, m[0], m[1], m[2], m[3], acc);
    *to = out[0];
}

/* Draws the spinning glow quad at an object, fading in with its timer. */
void spinning_glow_draw(Moby *moby) {
    vu0_q *rows;
    f32 angle[4];
    vu0_q m[4];
    f32 period = 25.333334f;
    Vars *vars = moby->vars;
    f32 fade = (f32)moby->timer / period;
    u32 color;
    s32 i;

    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    gs_set_texture_pal(&quad_corners, 0x27);
    fade = fade < 1.0f ? fade : 1.0f;
    fade = fade > 0.0f ? fade : 0.0f;
    color = color_mix_pal(0x80, 0xFF0000FF, fade);
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
    copy_aligned(quad_colors.texcoords, entry(billboard_texture_coords, 3), 0x20);
    angle[0] = (f32)(game_frame_count % 50 - 25) / period * 3.1415927f;
    angle[1] = 1.57079f;
    angle[2] = 0.0f;
    angle[3] = 1.0f;
    euler_rows(m, angle);
    rows = m;
    place(rows, m, fade * 3.0f, &vars->position);
    for (i = 0; i < 4; i++) {
        const vu0_q *turn = m;

        turn_to(&quad_corners[i], &billboard_corner_offsets[i], turn);
    }
    draw_buffers_submit_quad_pal(&quad_corners, 1);
}
