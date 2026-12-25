/* cflags: @divpad -mvu0-use-vf0-vf2 -fno-strict-aliasing -G16 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    vu0_q f0;
    u8 pad10[0x1F4];
    u8 f204;
    u8 pad205[0xB];
    s32 f210;
    u8 f214[4];
    u8 f218[4];
    s32 f21C;
    u8 pad220[0xC];
    u8 f22C;
    u8 f22D;
    u8 pad22E[2];
    f32 f230;
    s32 f234;
    f32 f238;
    f32 f23C;
    f32 f240;
    u8 pad244[8];
    f32 f24C;
    TexCoord f250[4];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Vars *fAC;
} Moby;

typedef struct {
    s32 count;
    u8 pad4[0xC];
    struct { vu0_q q; } points[1];
} Outline;

extern s32 game_frame_count;
extern s32 D_00220438[1];
f32 D_002218D0[4] = {4.0f, 5.0f, 2.0f, 3.0f};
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
extern void func_00453630(void *, s32);
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern u32 color_mix(u32, u32, f32);

/* Draws a flat outline: one plain pass, then four texture layers whose coordinates follow the camera point
 * center, and a dark cover when f204 is high. The points turned about the pivot are stored and not read again,
 * as on the disc. */
void func_L01_0046B7D8(Moby *moby, const Outline *outline, vu0_q center) {
    f32 offset_from_pivot[2];
    vu0_q pivot[1];
    TexCoord rotated_coords[64];
    u32 clear[64];
    Vars *vars = moby->fAC;
    f32 layer_base = 80.0f;
    s32 layers = 4;
    const f32 *sizes = D_002218D0;
    s32 opaque;
    s32 i;
    s32 layer;
    u32 color;

    opaque = 0;
    if (vars->f214[3] & 0x80) {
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
        u32 color = (vars->f214[3] << 24) | (vars->f214[2] << 16) | (vars->f214[1] << 8) | vars->f214[0];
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
                quad_corners.points[i] = vu0_add_z(quad_corners.points[i], vu0_load_x(vars->f24C));
            }
        } else {
            for (i = 0; i < outline->count; i++) {
                quad_corners.colors[i] = color;
                quad_corners.points[i] = vu0_copy_x(quad_corners.points[i], ((vu0_q *)outline)[i + 1]);
                quad_corners.points[i] = vu0_copy_y(quad_corners.points[i], ((vu0_q *)outline)[i + 1]);
                quad_corners.points[i] = vu0_copy_z(quad_corners.points[i], ((vu0_q *)outline)[i + 1]);
                quad_corners.points[i] = vu0_add_z(quad_corners.points[i], vu0_load_x(vars->f24C));
            }
        }
    }
    func_00453630(quad_corners.coords, outline->count * 8);
    draw_buffers_submit(&quad_corners, outline->count, 1, 1);
    if (vars->f230 != 0.0f) {
        f32 angle = (f32)(game_frame_count % (s32)vars->f230) / vars->f230 * 2.0f * 3.14159274f - 3.14159274f;
        f32 c, s;

        angle *= vars->f240;
        c = math_cos(angle);
        s = math_sin(angle);
        if (vars->f234) {
            pivot[0] = moby->f10;
        } else {
            pivot[0] = center;
        }
        for (i = 0; i < outline->count; i++) {
            offset_from_pivot[0] = (vu0_lane_x(quad_corners.points[i]) - ((f32 *)pivot)[0]) * vars->f238;
            offset_from_pivot[1] = (vu0_lane_y(quad_corners.points[i]) - ((f32 *)pivot)[1]) * vars->f23C;
            rotated_coords[i].u = offset_from_pivot[0] * c + offset_from_pivot[1] * s + ((f32 *)pivot)[0];
            rotated_coords[i].v = offset_from_pivot[1] * c - offset_from_pivot[0] * s + ((f32 *)pivot)[1];
        }
    }
    gs_set_texture(&quad_corners, vars->f210 + 0x62);
    {
        color = (vars->f218[3] << 24) | (vars->f218[2] << 16) | (vars->f218[1] << 8) | vars->f218[0];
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
        if (vars->f204 == 0 && layer == 3) {
            gs_set_register_cached(&quad_corners, 0x47, 0x51001, 0);
        }
        scale = *(f32 *)(at + (u32)sizes) / layer_base;
        x = vec_x(vars->f0);
        y = vec_y(vars->f0);
        x += (f32)(s32)((vec_x(center) - x) * scale) / scale;
        y += (f32)(s32)((vec_y(center) - y) * scale) / scale;
        origin = vu0_from_quad(center);
        origin = vu0_set_x(origin, vu0_float_x(x));
        origin = vu0_set_y(origin, vu0_float_x(y));
        offset = &vars->f250[layer];
        for (i = 0; i < outline->count; i++) {
            vu0_q corner = vu0_to_quad(origin);

            quad_corners.coords[i].u = (vu0_lane_x(quad_corners.points[i]) - vec_x(corner)) * scale * vars->f238 + offset->u;
            quad_corners.coords[i].v = (vu0_lane_y(quad_corners.points[i]) - vec_y(corner)) * scale * vars->f23C + offset->v;
        }
        if (vars->f204 == 0 && layer == 3) {
            draw_arrays_submit(&quad_corners, i, quad_corners.points, clear, quad_corners.coords, 1, 1);
        } else {
            draw_buffers_submit(&quad_corners, i, 1, 1);
        }
    }
    if (vars->f204 > 0x80) {
        gs_set_texture(&quad_corners, 0x16);
        i = 0;
        gs_set_blend_mode(&quad_corners, 8, 1, 1);
        D_00220438[0] |= 1;
        color = vars->f204 << 24;
        for (; i < outline->count; i++) {
            quad_corners.colors[i] = color;
        }
        draw_buffers_submit(&quad_corners, i, 1, 1);
    }
}
