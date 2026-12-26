/* cflags: @divpad -mvu0-use-vf0-vf5 -fno-strict-aliasing -G16 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    s32 outline;
    s32 texture;
    u8 color[4];
    u8 layer_color[4];
    s32 bright_layers;
    u8 pad14[0xC];
    u8 fade_in_pairs;
    u8 fade_out_pairs;
    u8 cover_alpha;
    u8 pad23;
    f32 spin_period;
    s32 pivot_at_moby;
    f32 scale_x;
    f32 scale_y;
    f32 spin_scale;
    u8 pad38[8];
    TexCoord layer_offsets[4];
    vu0_q pivot;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

typedef struct {
    s32 count;
    u8 pad04[0xC];
    struct { vu0_q q; } points[1];
} Outline;

typedef struct {
    vu0_q *points;
    u32 *colors;
    TexCoord *coords;
    u32 *clear;
} DrawContext;

extern s32 game_frame_count;
extern s32 D_00220438[1];
f32 textured_outline_layer_sizes[4] = {4.0f, 5.0f, 2.0f, 3.0f};
extern DrawContext quad_corners;
/* The clear list of the draw context, by its own address. */
extern struct { u32 *list; } D_00222B1C;
extern Outline *level_splines[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern void draw_arrays_submit(void *, s32, const void *, const void *, const void *, s32, s32);
extern void gs_set_register_cached(void *, s32, u64, s32);
extern void mem_clear_quadword_pairs(void *, s32);
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern u32 color_mix(u32, u32, f32);

/* The quadword of two pairs of floats. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Writes the first two lanes of a vector as a texture coordinate. */
static __inline__ void put_coord(TexCoord *out, vu0_q v) {
    vu0_q r[1];

    r[0] = v;
    *out = *(TexCoord *)r;
}

/* A point turned about a pivot, its offset scaled by lanes first. */
static __inline__ vu0_q turn_flat(vu0_q point, vu0_q pivot, vu0_q scale, f32 c, f32 s, vu0_q none) {
    vu0_q way = vu0_mul_xyz(vu0_sub_xyz(point, pivot), scale);
    vu0_q r = pivot;
    f32 x = vec_x(way);
    f32 y = vec_y(way);

    r = vu0_add_xyz(r, vu0_scale_xyz(way, vu0_float_x(c)));
    return vu0_add_xyz(r, vu0_join(vu0_xy_floats(y * s, -x * s), none));
}

/* Draws a flat outline taken from a path: a base pass, then four texture layers whose
   coordinates can turn about a pivot over time, and a dark cover when the cover alpha is above
   0x80. Colors can fade over the first and last point pairs. */
void textured_outline_draw(Moby *moby) {
    vu0_q turned[64];
    u32 *clear;
    Vars *vars;
    f32 size, still;
    Outline *outline;
    s32 left;
    s32 solid;
    s32 i;
    s32 layer;
    u32 color;

    for (left = 63; left != -1; left--) {
    }
    clear = D_00222B1C.list;
    size = 80.0f;
    vars = moby->vars;
    outline = level_splines[vars->outline];
    solid = 0;
    if (vars->color[3] & 0x80) {
        solid = 1;
        if (vars->fade_in_pairs || vars->fade_out_pairs) solid = 0;
    }
    if (solid) {
        gs_set_blend_mode(&quad_corners, 4, 1, 1);
    } else {
        gs_set_blend_mode(&quad_corners, 2, 1, 1);
    }
    gs_set_texture(&quad_corners, 0x16);
    {
    u32 color = (vars->color[3] << 24) | (vars->color[2] << 16) | (vars->color[1] << 8) | vars->color[0];
    if (vars->fade_in_pairs || vars->fade_out_pairs) {
        s32 first = vars->fade_in_pairs * 2;
        s32 last = vars->fade_out_pairs * 2;
        u32 faded = color & 0xFFFFFF;

        for (i = 0; i < outline->count; i++) {
            if (i <= first) {
                quad_corners.colors[i] = color_mix(faded, color, (f32)(i / 2) / (f32)vars->fade_in_pairs);
            } else if (i >= outline->count - last) {
                quad_corners.colors[i] = color_mix(faded, color, (f32)((outline->count - i - 1) / 2) / (f32)vars->fade_out_pairs);
            } else {
                quad_corners.colors[i] = color;
            }
            quad_corners.points[i] = outline->points[i].q;
        }
    } else {
        for (i = 0; i < outline->count; i++) {
            quad_corners.colors[i] = color;
            quad_corners.points[i] = outline->points[i].q;
        }
    }
    }
    mem_clear_quadword_pairs(quad_corners.coords, outline->count * 8);
    draw_buffers_submit(&quad_corners, outline->count, 1, 1);
    if (vars->spin_period != 0.0f) {
        f32 angle = (f32)(game_frame_count % (s32)vars->spin_period) / vars->spin_period * 2.0f * 3.14159274f - 3.14159274f;
        f32 c, s;
        vu0_q pivot;

        angle *= vars->spin_scale;
        c = math_cos(angle);
        s = math_sin(angle);
        if (vars->pivot_at_moby) {
            pivot = moby->position;
        } else {
            pivot = vars->pivot;
        }
        for (i = 0; i < outline->count; i++) {
            vu0_q rates = vu0_load_xy(vars->scale_x, vars->scale_y);
            vu0_q none = vu0_z_const(0);

            turned[i] = turn_flat(quad_corners.points[i], vu0_from_quad(pivot), join(rates, none), c, s, none);
        }
    }
    gs_set_texture(&quad_corners, vars->texture + 0x62);
    color = (vars->layer_color[3] << 24) | (vars->layer_color[2] << 16) | (vars->layer_color[1] << 8) | vars->layer_color[0];
    if (vars->fade_in_pairs || vars->fade_out_pairs) {
        s32 first = vars->fade_in_pairs * 2;
        s32 last = vars->fade_out_pairs * 2;
        u32 faded = color & 0xFFFFFF;

        for (i = 0; i < outline->count; i++) {
            if (i <= first) {
                quad_corners.colors[i] = color_mix(faded, color, (f32)(i / 2) / (f32)vars->fade_in_pairs);
            } else if (i >= outline->count - last) {
                quad_corners.colors[i] = color_mix(faded, color, (f32)((outline->count - i - 1) / 2) / (f32)vars->fade_out_pairs);
            } else {
                quad_corners.colors[i] = color;
            }
            *(clear + i) = quad_corners.colors[i] & 0xFFFFFF;
        }
    } else {
        for (i = 0; i < outline->count; i++) {
            quad_corners.colors[i] = color;
            *(clear + i) = quad_corners.colors[i] & 0xFFFFFF;
        }
    }
    still = 0.0f;
    for (layer = 0; layer < 4; layer++) {
        s32 at = layer * 4;
        f32 scale;
        vu0_q offset;

        if (layer & 1) {
            if (vars->bright_layers) {
                gs_set_blend_mode(&quad_corners, 0xB, 1, 1);
            } else {
                gs_set_blend_mode(&quad_corners, 9, 1, 1);
            }
        } else {
            gs_set_blend_mode(&quad_corners, 8, 1, 1);
        }
        if (vars->cover_alpha == 0 && layer == 3) {
            gs_set_register_cached(&quad_corners, 0x47, 0x51001, 0);
        }
        scale = *(f32 *)(at + (u32)textured_outline_layer_sizes) / size;
        offset = pcpyld_asm(0, vu0_load_xy(vars->layer_offsets[layer].u, vars->layer_offsets[layer].v));
        if (vars->spin_period != still) {
            for (i = 0; i < outline->count; i++) {
                put_coord(&quad_corners.coords[i], vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(turned[i], vars->pivot), vu0_float_x(scale)), vu0_from_quad(offset)));
            }
        } else {
            for (i = 0; i < outline->count; i++) {
                put_coord(&quad_corners.coords[i], vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(quad_corners.points[i], vars->pivot), vu0_float_x(scale)), vu0_from_quad(offset)));
            }
        }
        if (vars->cover_alpha == 0 && layer == 3) {
            draw_arrays_submit(&quad_corners, i, quad_corners.points, clear, quad_corners.coords, 1, 1);
        } else {
            draw_buffers_submit(&quad_corners, i, 1, 1);
        }
    }
    if (vars->cover_alpha > 0x80) {
        gs_set_texture(&quad_corners, 0x16);
        i = 0;
        gs_set_blend_mode(&quad_corners, 8, 1, 1);
        D_00220438[0] |= 1;
        color = vars->cover_alpha << 24;
        for (; i < outline->count; i++) {
            quad_corners.colors[i] = color;
        }
        draw_buffers_submit(&quad_corners, i, 1, 1);
    }
}
