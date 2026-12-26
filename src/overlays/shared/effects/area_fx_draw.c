/* cflags: @divpad -mvu0-use-vf0-vf2 -fno-strict-aliasing -G16 */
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
    vu0_q center;
    u8 pad10[0x1F4];
    u8 cover_alpha;
    u8 pad205[0xB];
    s32 texture_base;
    u8 plain_color[4];
    u8 layer_color[4];
    s32 f21C;
    u8 pad220[0xC];
    u8 f22C;
    u8 f22D;
    u8 pad22E[2];
    f32 rotation_period;
    s32 turns_points;
    f32 u_scale;
    f32 v_scale;
    f32 rotation_sign;
    u8 pad244[8];
    f32 height;
    TexCoord layer_offsets[4];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *pvars;
} Moby;

typedef struct {
    s32 count;
    u8 pad4[0xC];
    struct { vu0_q q; } points[1];
} Outline;

extern s32 game_frame_count;
extern s32 D_00220438[1];
f32 area_fx_layer_sizes[4] = {4.0f, 5.0f, 2.0f, 3.0f};
typedef struct {
    vu0_q *points;
    u32 *colors;
    TexCoord *coords;
} DrawContext;

extern DrawContext quad_corners;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern void draw_arrays_submit(void *, s32, const void *, const void *, const void *, s32, s32);
extern void gs_set_register_cached(void *, s32, u64, s32);
extern void mem_clear_quadword_pairs(void *, s32);
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern u32 color_mix(u32, u32, f32);

/* Draws a flat outline: one plain pass, then four texture layers whose coordinates follow the camera point
 * center, and a dark cover when f204 is high. The points turned about the pivot are stored and not read again,
 * as on the disc. */
void area_fx_draw(Moby *moby, const Outline *outline, vu0_q center) {
    f32 offset_from_pivot[2];
    vu0_q pivot[1];
    TexCoord rotated_coords[64];
    u32 clear[64];
    Vars *vars = moby->pvars;
    f32 layer_base = 80.0f;
    s32 layers = 4;
    const f32 *sizes = area_fx_layer_sizes;
    s32 opaque;
    s32 i;
    s32 layer;
    u32 color;

    opaque = 0;
    if (vars->plain_color[3] & 0x80) {
        opaque = 1;
        if (vars->f22C || vars->f22D) opaque = 0;
    }
    if (opaque) {
        gs_set_blend_mode(&quad_corners, 4, 1, 1);
    } else {
        gs_set_blend_mode(&quad_corners, 2, 1, 1);
    }
    gs_set_texture(&quad_corners, 0x16);
    {
        u32 color = (vars->plain_color[3] << 24) | (vars->plain_color[2] << 16) | (vars->plain_color[1] << 8) | vars->plain_color[0];
        if (vars->f22C || vars->f22D) {
            s32 first = vars->f22C * 2;
            s32 last = vars->f22D * 2;
            u32 faded = color & 0xFFFFFF;

            for (i = 0; i < outline->count; i++) {
                if (i <= first) {
                    quad_corners.colors[i] = color_mix(faded, color, (f32)(i / 2) / (f32)vars->f22C);
                } else if (i >= outline->count - last) {
                    quad_corners.colors[i] = color_mix(faded, color, (f32)((outline->count - i - 1) / 2) / (f32)vars->f22D);
                } else {
                    quad_corners.colors[i] = color;
                }
                quad_corners.points[i] = vu0_copy_x(quad_corners.points[i], ((vu0_q *)outline)[i + 1]);
                quad_corners.points[i] = vu0_copy_y(quad_corners.points[i], ((vu0_q *)outline)[i + 1]);
                quad_corners.points[i] = vu0_copy_z(quad_corners.points[i], ((vu0_q *)outline)[i + 1]);
                quad_corners.points[i] = vu0_add_z(quad_corners.points[i], vu0_load_x(vars->height));
            }
        } else {
            for (i = 0; i < outline->count; i++) {
                quad_corners.colors[i] = color;
                quad_corners.points[i] = vu0_copy_x(quad_corners.points[i], ((vu0_q *)outline)[i + 1]);
                quad_corners.points[i] = vu0_copy_y(quad_corners.points[i], ((vu0_q *)outline)[i + 1]);
                quad_corners.points[i] = vu0_copy_z(quad_corners.points[i], ((vu0_q *)outline)[i + 1]);
                quad_corners.points[i] = vu0_add_z(quad_corners.points[i], vu0_load_x(vars->height));
            }
        }
    }
    mem_clear_quadword_pairs(quad_corners.coords, outline->count * 8);
    draw_buffers_submit(&quad_corners, outline->count, 1, 1);
    if (vars->rotation_period != 0.0f) {
        f32 angle = (f32)(game_frame_count % (s32)vars->rotation_period) / vars->rotation_period * 2.0f * 3.14159274f - 3.14159274f;
        f32 c, s;

        angle *= vars->rotation_sign;
        c = math_cos(angle);
        s = math_sin(angle);
        if (vars->turns_points) {
            pivot[0] = moby->position;
        } else {
            pivot[0] = center;
        }
        for (i = 0; i < outline->count; i++) {
            offset_from_pivot[0] = (vu0_lane_x(quad_corners.points[i]) - ((f32 *)pivot)[0]) * vars->u_scale;
            offset_from_pivot[1] = (vu0_lane_y(quad_corners.points[i]) - ((f32 *)pivot)[1]) * vars->v_scale;
            rotated_coords[i].u = offset_from_pivot[0] * c + offset_from_pivot[1] * s + ((f32 *)pivot)[0];
            rotated_coords[i].v = offset_from_pivot[1] * c - offset_from_pivot[0] * s + ((f32 *)pivot)[1];
        }
    }
    gs_set_texture(&quad_corners, vars->texture_base + 0x62);
    {
        color = (vars->layer_color[3] << 24) | (vars->layer_color[2] << 16) | (vars->layer_color[1] << 8) | vars->layer_color[0];
        if (vars->f22C || vars->f22D) {
            s32 first = vars->f22C * 2;
            s32 last = vars->f22D * 2;
            u32 faded = color & 0xFFFFFF;

            for (i = 0; i < outline->count; i++) {
                if (i <= first) {
                    quad_corners.colors[i] = color_mix(faded, color, (f32)(i / 2) / (f32)vars->f22C);
                } else if (i >= outline->count - last) {
                    quad_corners.colors[i] = color_mix(faded, color, (f32)((outline->count - i - 1) / 2) / (f32)vars->f22D);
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
    }
    for (layer = 0; layer < layers; layer++) {
        s32 at = layer * 4;
        f32 scale;
        f32 x, y;
        vu0_q origin;
        const TexCoord *offset;

        if (layer & 1) {
            if (vars->f21C) {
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
        scale = *(f32 *)(at + (u32)sizes) / layer_base;
        x = vec_x(vars->center);
        y = vec_y(vars->center);
        x += (f32)(s32)((vec_x(center) - x) * scale) / scale;
        y += (f32)(s32)((vec_y(center) - y) * scale) / scale;
        origin = vu0_from_quad(center);
        origin = vu0_set_x(origin, vu0_float_x(x));
        origin = vu0_set_y(origin, vu0_float_x(y));
        offset = &vars->layer_offsets[layer];
        for (i = 0; i < outline->count; i++) {
            vu0_q corner = vu0_to_quad(origin);

            quad_corners.coords[i].u = (vu0_lane_x(quad_corners.points[i]) - vec_x(corner)) * scale * vars->u_scale + offset->u;
            quad_corners.coords[i].v = (vu0_lane_y(quad_corners.points[i]) - vec_y(corner)) * scale * vars->v_scale + offset->v;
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
