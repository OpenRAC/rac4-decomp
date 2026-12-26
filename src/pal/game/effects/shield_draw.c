/* cflags: -G16 @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    f32 x, y;
} Vec2;

/* A point of a texture, and the two words it is handed over as. */
typedef union {
    Vec2 point;
    struct {
        u32 low, high;
    } words;
} Centre;

/* What a shield keeps for itself. */
typedef struct {
    u8 pad00[0x14];
    s16 time;
    u8 pad16[0x16];
    s16 colored;
    u8 pad2E[5];
    u8 team;
    u8 pad34[0x3C];
    f32 slide;
    f32 band;
    f32 grid;
    f32 noise;
} Vars;

/* An object. */
typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q front;
} Moby;

/* The strip that is being drawn: its points, colours and texture coordinates. */
typedef struct {
    vu0_q *points;
    s32 *colors;
    Vec2 *coords;
} DrawContext;

/* Half the width and the height of the band. */
Vec2 shield_band_radii = { 0.91f, 1.41f };

extern s32 is_online_game[2];
extern DrawContext D_00221370;
extern vu0_q camera_view_axes[];
extern s32 effect_team_colors[];

extern void shield_fill_strip_colors(void *, u32);
extern s32 shield_write_mirrored_uvs(void *, f32, f32, f32, f32);
extern s32 shield_write_strip_vertices(Moby *, u32);
extern void shield_write_band_vertices(Moby *, Vec2 *, u32, f32, f32, f32, f32, f32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern void points_scale_about_center(void *, f32, f32, u64, s32, Vec2 *);
extern s32 color_mix_pal(s32, s32, f32);
extern s32 color_cycle_get(s32);

/* A part of a whole. */
static __inline__ f32 share(f32 part, f32 whole) {
    return part / whole;
}

/* The dot product of two vectors. */
static __inline__ f32 dot_of(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* Scales the texture coordinates of a strip about a centre. */
static __inline__ void scale_strip(DrawContext *strip, Centre centre, f32 x, f32 y, s32 count) {
    points_scale_about_center(strip, x, y, (u64)centre.words.high << 32 | centre.words.low, count, strip->coords);
}

/* Scales the texture coordinates of the strip that is being drawn. */
static __inline__ void scale_coords(Centre centre, f32 x, f32 y, s32 count) {
    scale_strip(&D_00221370, centre, x, y, count);
}

/* Draws an object's shield: two sheets that slide against each other and, unless `is_online_game` is 1, two more sheets and a
 * band. Each scaling has a block of its own, so that all of them share the same stack. */
void shield_draw(Moby *moby) {
    Vars *vars = moby->vars;
    s32 color = effect_team_colors[vars->team];
    s32 count;
    s32 behind;

    if (vars->colored != 0) {
        color = color_cycle_get(0x80);
    }
    color = (color_mix_pal(color, 0xFF000000, 0.75f) & 0xFFFFFF) | 0x99000000;
    if (moby->state == 5) {
        f32 part = share((f32)vars->time, 17.0f);

        color = color_mix_pal(0, color, part);
    }
    behind = 0.0f < dot_of(camera_view_axes[0], moby->front);
    count = shield_write_strip_vertices(moby, color);
    {
        Centre centre = { { 0.5f, 0.5f } };
        f32 back = -1.0f;

        shield_write_mirrored_uvs(moby, vars->slide, 0.0f, 1.0f, 1.0f);
        {
            scale_coords(centre, 1.0f, 1.0f, count);
        }
        gs_set_texture_pal(&D_00221370, 0x2A);
        gs_set_blend_mode(&D_00221370, 1, 1, 1);
        draw_buffers_submit(&D_00221370, count, 1, 1);
        shield_write_mirrored_uvs(moby, -vars->slide, 0.0f, 1.0f, 1.0f);
        {
            scale_coords(centre, back, 1.0f, count);
        }
        draw_buffers_submit(&D_00221370, count, 1, 1);
        if (is_online_game[0] == 1) {
            return;
        }
        shield_write_mirrored_uvs(moby, vars->noise, -0.1f, 1.0f, 2.0f);
        {
            scale_coords(centre, 1.0f, 1.0f, count);
        }
        gs_set_texture_pal(&D_00221370, 0x1A);
        gs_set_blend_mode(&D_00221370, 0, 1, 1);
        draw_buffers_submit(&D_00221370, count, 1, 1);
        if (is_online_game[0] == 1) {
            return;
        }
        shield_write_mirrored_uvs(moby, 0.0f, vars->grid, 1.0f, 2.5f);
        shield_fill_strip_colors(moby, 0xFF151515);
        gs_set_texture_pal(&D_00221370, 0x1C);
        gs_set_blend_mode(&D_00221370, 0, 1, 1);
        draw_buffers_submit(&D_00221370, count, 1, 1);
        if (is_online_game[0] == 1) {
            return;
        }
        shield_write_band_vertices(moby, &shield_band_radii, 0xAF202020, behind ? -vars->band : vars->band, -3.0f, 1.7f, 2.0f, 1.0f);
        if (behind) {
            scale_coords(centre, back, 1.0f, 4);
        }
        gs_set_texture_pal(&D_00221370, 9);
        gs_set_blend_mode(&D_00221370, 0, 1, 1);
        draw_buffers_submit(&D_00221370, 4, 1, 1);
    }
}
