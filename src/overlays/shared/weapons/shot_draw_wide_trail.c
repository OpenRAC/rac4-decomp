/* cflags: @divpad -mvu0-use-vf0-vf10 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    u32 *colors;
    TexCoord *texcoords;
} DrawColors;

typedef struct {
    u8 pad0[0x38];
    f32 f38;
    u8 pad3C[0x4B - 0x3C];
    u8 kind;
    u8 pad4C[0x54 - 0x4C];
    s32 color_index;
} ShotVars;

typedef struct {
    u8 pad0[0x10];
    u32 wide_color;
    u8 pad14[0x1C - 0x14];
    f32 wide_half_width;
    u8 pad20[0x2C - 0x20];
    f32 f2C;
    f32 wide_near_fraction;
    u8 pad34[0x3C - 0x34];
    s32 wide_texture;
    u8 pad40[0x48 - 0x40];
    s32 wide_texcoord_set;
    u8 pad4C[0x54 - 0x4C];
    s32 wide_blend_mode;
} ShotKind;

extern vu0_q *quad_corners;
extern DrawColors quad_colors;
extern TexCoord strip_texcoord_sets[][4];
extern u32 shot_colors[][4];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern u32 color_mix(u32, u32, f32);

/* Copies a sprite kind's four texture coordinates, moved by (u, v). */
static __inline__ void set_texcoords(s32 kind, f32 u, f32 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        quad_colors.texcoords[i].u = strip_texcoord_sets[kind][i].u + u;
        quad_colors.texcoords[i].v = strip_texcoord_sets[kind][i].v + v;
    }
}

/* Draws a shot's trail as a strip of eight corners along its way, in the team's colour, with a texture that moves. */
void shot_draw_wide_trail(ShotVars *shot, ShotKind *kind, vu0_q at, vu0_q way, vu0_q side) {
    vu0_q near, far, edge = side;

    near = vu0_add_xyz(at, vu0_scale_xyz(way, vu0_load_x(kind->wide_near_fraction)));
    far = vu0_add_xyz(at, vu0_scale_xyz(way, vu0_float_x(1.0f - kind->f2C)));
    edge = vu0_resize_at(&edge, kind->wide_half_width);
    quad_corners[0] = vu0_add_xyz(at, edge);
    quad_corners[1] = vu0_sub_xyz(at, edge);
    quad_corners[2] = vu0_add_xyz(near, edge);
    quad_corners[3] = vu0_sub_xyz(near, edge);
    quad_corners[4] = vu0_add_xyz(far, edge);
    quad_corners[5] = vu0_sub_xyz(far, edge);
    quad_corners[6] = vu0_add_xyz(quad_corners[0], way);
    quad_corners[7] = vu0_add_xyz(quad_corners[1], way);
    if (shot->color_index == -1) {
        quad_colors.colors[0] = kind->wide_color & 0xFFFFFF;
        quad_colors.colors[2] = kind->wide_color;
    } else if (shot->kind == 2) {
        u32 color = color_mix(shot_colors[shot->color_index][0], 0x606060, 0.5f);

        quad_colors.colors[0] = color;
        quad_colors.colors[2] = color | 0x80000000;
    } else {
        u32 color = color_mix(shot_colors[shot->color_index][0], 0x808080, 0.5f);

        quad_colors.colors[0] = color;
        quad_colors.colors[2] = color | 0x80000000;
    }
    quad_colors.colors[1] = quad_colors.colors[0];
    quad_colors.colors[3] = quad_colors.colors[2];
    quad_colors.colors[4] = quad_colors.colors[2];
    quad_colors.colors[5] = quad_colors.colors[2];
    quad_colors.colors[6] = quad_colors.colors[0];
    quad_colors.colors[7] = quad_colors.colors[0];
    set_texcoords(kind->wide_texcoord_set, shot->f38, 0.0f);
    quad_colors.texcoords[4] = quad_colors.texcoords[0];
    quad_colors.texcoords[5] = quad_colors.texcoords[1];
    quad_colors.texcoords[6] = quad_colors.texcoords[2];
    quad_colors.texcoords[7] = quad_colors.texcoords[3];
    gs_set_texture(&quad_corners, kind->wide_texture);
    gs_set_blend_mode(&quad_corners, kind->wide_blend_mode, 1, 1);
    draw_buffers_submit(&quad_corners, 8, 1, 1);
}
