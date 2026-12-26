/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

/*
 * The colours and the texture corners of the quad that is drawn.
 */
typedef struct {
    s32 *colors;
    s32 *texture_coords;
} QuadBuffers;

typedef struct {
    u8 pad0[0x108];
    u8 *bones;
    u8 pad10C[0x1B4 - 0x10C];
    f32 power;
    u8 pad1B8[0x2B0 - 0x1B8];
    vu0_q end_a;
    vu0_q end_b;
} Vars;

extern s32 game_frame_count;

/*
 * The quad that is drawn: its four points, then its colours and texture corners.
 */
extern vu0_q *quad_corners;
extern QuadBuffers quad_colors;

/*
 * The axes of the camera.
 */
extern vu0_q camera_view_axes[];

/*
 * The corners of a quad around its centre, and the texture corners of the glow.
 */
extern vu0_q billboard_corner_offsets[];
extern u8 billboard_texture_coords[];

/*
 * Four points of the finished state that glow as well.
 */
extern vu0_q beam_gun_first_arc_ends;
extern vu0_q beam_gun_first_arc_far_end;
extern vu0_q beam_gun_second_arc_ends;
extern vu0_q beam_gun_second_arc_far_end;

/* The shape of the beams, 16 numbers for each of the four that are drawn. */
extern f32 wave_band_scrolls[];
extern f32 wave_band_phases[];
extern f32 wave_band_phase_speeds[];

s32 beam_gun_frame = 0;

extern s32 random_next_int(void);
extern void gs_set_blend_mode(
    void *context,
    s32 a1,
    s32 a2,
    s32 a3
);
extern void gs_set_texture_pal(void *context, s32 texture);
extern void draw_buffers_submit_quad_pal(void *p, s32 flags);
extern void copy_aligned(
    s32 *to,
    void *from,
    s32 bytes
);
extern f32 math_sin(f32);
extern s32 color_mix_pal(
    s32 from,
    s32 to,
    f32 part
);
extern void moby_joint_world_position_pal(
    void *bones,
    s32 index,
    vu0_q *point
);
extern f32 rand_range_pal(
    f32 low,
    f32 high
);
extern vu0_q vector_lerp(
    vu0_q from,
    vu0_q to,
    f32 part
);
extern void beam_puff_spawn(u8 *, s32, f32);
extern void muzzle_spark_spawn(u8 *, s32);
extern void beam_gun_spark_spawn(vu0_q);
extern void wave_band_draw(
    vu0_q start,
    vu0_q end,
    s32 points,
    s32 a3,
    f32 *widths,
    f32 *across,
    f32 *along,
    s32 color,
    f32 alpha
);

/* v scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q saved[2];

    v = vu0_resize_in(v, length, saved);
    return v;
}

/* The quadword at p. */
static __inline__ vu0_q load(const vu0_q *p) {
    return *p;
}

/* The point v moved by the matrix m. */
static __inline__ void transform(vu0_q *out, const vu0_q *m, vu0_q v) {
    vu0_q r[1];
    s32 acc;

    r[0] = vu0_turn4_row(v, load(m), m[1], m[2], m[3], acc);
    *out = r[0];
}

/*
 * A matrix that faces the camera: the view direction, the two axes across it scaled to the size of the quad, and a
 * position pushed along the view direction.
 */
static __inline__ void face_camera(vu0_q *m, const vu0_q *pos, f32 length, vu0_q size) {
    vu0_q forward = camera_view_axes[0];
    vu0_q right = vu0_scale_xyz(camera_view_axes[1], size);
    vu0_q up = vu0_scale_xyz(camera_view_axes[2], size);
    vu0_q centre = vu0_set_w(vu0_add_apart_xyz(resize(forward, -length), *pos), vu0_w_const(0x3F80));

    m[0] = forward;
    m[1] = right;
    m[2] = up;
    m[3] = centre;
}

/* Draws one textured quad at pos that faces the camera. */
static __inline__ void draw_quad(const vu0_q *pos, f32 length, vu0_q size) {
    vu0_q m[4];
    s32 i;

    face_camera(m, pos, length, size);
    for (i = 0; i < 4; i++) {
        transform(&quad_corners[i], m, billboard_corner_offsets[i]);
    }
    draw_buffers_submit_quad_pal(&quad_corners, 1);
}

/* Entry i of a table of 0x20 byte entries. */
static __inline__ u8 *entry(u8 *table, s32 i) {
    return table + i * 0x20;
}

/*
 * Draws the glow at the far ends of the two beams. A macro, so that both quads take their size from one source line: the
 * disc has one copy of it for the two.
 */
#define DRAW_ENDS(pv, size)               \
    draw_quad(&(pv)->end_a, 0.0f, size);   \
    draw_quad(&(pv)->end_b, 0.0f, size)

/*
 * Draws the glow of the object: particles, the two beams and the camera-facing glow quads. colour is read before it is
 * set, as on the disc: the first four stores put an unset $s7 into the colours of the quad, which are set again later.
 */
void beam_gun_glow_draw(u8 *moby) {
    vu0_q left_point;
    vu0_q right_point;
    Vars *pvars = *(Vars **)(moby + 0xAC);
    f32 pulse, width, push, scale;
    s32 colour;
    s32 vf15;

    if (moby[0x69] == 3) {
        moby_joint_world_position_pal(pvars->bones, 8, &left_point);
        moby_joint_world_position_pal(pvars->bones, 9, &right_point);
        if (!(beam_gun_frame & 7)) {
            beam_puff_spawn(moby, 0, pvars->power);
            beam_puff_spawn(moby, 1, pvars->power);
        }
        wave_band_draw(right_point, pvars->end_b, 0x66, 0x10,
                          wave_band_scrolls, wave_band_phases, wave_band_phase_speeds, 0xA0FF1F7F, 0.75f);
        wave_band_draw(left_point, pvars->end_a, 0x66, 0x10,
                          wave_band_scrolls + 16, wave_band_phases + 16, wave_band_phase_speeds + 16, 0xA0FF1F7F, 0.75f);
        wave_band_draw(right_point, pvars->end_b, 0x66, 0x10,
                          wave_band_scrolls + 32, wave_band_phases + 32, wave_band_phase_speeds + 32, 0xA0FF7F7F, 0.525f);
        wave_band_draw(left_point, pvars->end_a, 0x66, 0x10,
                          wave_band_scrolls + 48, wave_band_phases + 48, wave_band_phase_speeds + 48, 0xA0FF7F7F, 0.525f);
    } else {
        moby_joint_world_position_pal(moby, 3, &right_point);
        moby_joint_world_position_pal(moby, 2, &left_point);
        wave_band_draw(right_point, pvars->end_b, 0x66, 0x10,
                          wave_band_scrolls, wave_band_phases, wave_band_phase_speeds, 0xA0FF0000, 0.5f);
        wave_band_draw(left_point, pvars->end_a, 0x66, 0x10,
                          wave_band_scrolls + 16, wave_band_phases + 16, wave_band_phase_speeds + 16, 0xA0FF0000, 0.5f);
        wave_band_draw(right_point, pvars->end_b, 0x66, 0x10,
                          wave_band_scrolls + 32, wave_band_phases + 32, wave_band_phase_speeds + 32, 0xFFFF7F7F, 0.35f);
        wave_band_draw(left_point, pvars->end_a, 0x66, 0x10,
                          wave_band_scrolls + 48, wave_band_phases + 48, wave_band_phase_speeds + 48, 0xFFFF7F7F, 0.35f);
    }
    muzzle_spark_spawn(moby, 0);
    muzzle_spark_spawn(moby, 1);
    muzzle_spark_spawn(moby, 0);
    muzzle_spark_spawn(moby, 1);
    beam_gun_frame++;
    if (random_next_int() & 1) {
        if (beam_gun_frame & 1) {
            f32 t = rand_range_pal(0.0f, 1.0f);

            beam_gun_spark_spawn(vector_lerp(right_point, pvars->end_b, t));
        } else {
            f32 t = rand_range_pal(0.0f, 1.0f);

            beam_gun_spark_spawn(vector_lerp(left_point, pvars->end_a, t));
        }
    }
    vector_lerp(left_point, right_point, 0.5f);
    if (moby[0x69] == 3) {
        vu0_q pair;
        f32 sc[2];

        moby_joint_world_position_pal(pvars->bones, 8, &left_point);
        moby_joint_world_position_pal(pvars->bones, 9, &right_point);
        pair = vu0_call_c60(*(f32 *)(moby + 0xF8), vf15);
        sc[0] = vec_x(pair);
        sc[1] = vec_x(__builtin_prot3w(pair));
        vector_lerp(left_point, right_point, 0.5f);
    } else {
        vu0_q pair;
        f32 sc[2];

        moby_joint_world_position_pal(moby, 2, &left_point);
        moby_joint_world_position_pal(moby, 3, &right_point);
        pair = vu0_call_c60(*(f32 *)(moby + 0xF8), vf15);
        sc[0] = vec_x(pair);
        sc[1] = vec_x(__builtin_prot3w(pair));
        vector_lerp(left_point, right_point, 0.5f);
    }

    pulse = math_sin((f32)(game_frame_count % 8) / 8.0f * 2.0f * 3.14159265f - 3.14159265f) * 0.5f + 0.5f;
    width = (pulse * 0.5f + 0.5f + 0.5f) * 0.75f;
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    gs_set_texture_pal(&quad_corners, 0x4B);
    quad_colors.colors[0] = colour;
    quad_colors.colors[1] = colour;
    quad_colors.colors[2] = colour;
    quad_colors.colors[3] = colour;
    copy_aligned(quad_colors.texture_coords, entry(billboard_texture_coords, 3), 0x20);
    if (moby[0x69] == 3) {
        push = 0.25f;
        colour = color_mix_pal(0x7FFF1F7F, 0xFFFF1F7F, pulse);
        scale = 1.5f;
    } else {
        push = 0.0f;
        colour = color_mix_pal(0x7FFF2F2F, 0xFFFF2F2F, pulse);
        scale = 1.0f;
    }
    draw_quad(&left_point, push, vu0_float_x(width * scale));
    draw_quad(&right_point, push, vu0_float_x(width * scale));
    DRAW_ENDS(pvars, vu0_lit_x(0.75f));
    if (moby[0x69] == 3) {
        draw_quad(&beam_gun_second_arc_ends, 0.0f, vu0_float_x(width));
        draw_quad(&beam_gun_first_arc_ends, 0.0f, vu0_float_x(width));
        draw_quad(&beam_gun_second_arc_far_end, 0.0f, vu0_float_x(width));
        draw_quad(&beam_gun_first_arc_far_end, 0.0f, vu0_float_x(width));
    }
    colour &= 0xFFFFFF;
    colour |= 0xFF000000;
    quad_colors.colors[0] = colour;
    quad_colors.colors[1] = colour;
    quad_colors.colors[2] = colour;
    quad_colors.colors[3] = colour;
    draw_quad(&left_point, push, vu0_float_x(width * 0.8f * scale));
    draw_quad(&right_point, push, vu0_float_x(width * 0.8f * scale));
    DRAW_ENDS(pvars, vu0_lit_x(0.6f));
    if (moby[0x69] == 3) {
        draw_quad(&beam_gun_second_arc_ends, 0.0f, vu0_float_x(width * 0.8f));
        draw_quad(&beam_gun_first_arc_ends, 0.0f, vu0_float_x(width * 0.8f));
        draw_quad(&beam_gun_second_arc_far_end, 0.0f, vu0_float_x(width * 0.8f));
        draw_quad(&beam_gun_first_arc_far_end, 0.0f, vu0_float_x(width * 0.8f));
    }
}
