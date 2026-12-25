/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    u32 *colors;
    TexCoord *texcoords;
} DrawColors;

typedef struct {
    u8 pad0[0x4B];
    u8 f4B;
    u8 pad4C[0x54 - 0x4C];
    s32 f54;
} Shot;

typedef struct {
    u8 pad0[0x14];
    u32 f14;
    u8 pad18[0x20 - 0x18];
    f32 f20;
    u8 pad24[0x34 - 0x24];
    f32 f34;
    u8 pad38[0x40 - 0x38];
    s32 f40;
    u8 pad44[0x4C - 0x44];
    s32 f4C;
    u8 pad50[0x54 - 0x50];
    s32 f54;
    s32 f58;
} ShotKind;

extern vu0_q *quad_corners;
extern DrawColors quad_colors;
extern u8 strip_texcoord_sets[];
extern u32 shot_colors[][4];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Draws a shot's trail as a strip of six corners: a quad and its tip along the way, in the team's colour. */
void func_L01_00429CB8(Shot *shot, ShotKind *kind, vu0_q at, vu0_q way, vu0_q side) {
    vu0_q middle, saved[2];

    side = vu0_resize_in(side, kind->f20, saved);
    quad_corners[0] = vu0_add_xyz(at, side);
    quad_corners[1] = vu0_sub_xyz(at, side);
    middle = vu0_add_xyz(at, vu0_scale_xyz(way, vu0_load_x(kind->f34)));
    quad_corners[2] = vu0_add_xyz(middle, side);
    quad_corners[3] = vu0_sub_xyz(middle, side);
    quad_corners[4] = vu0_add_xyz(quad_corners[0], way);
    quad_corners[5] = vu0_add_xyz(quad_corners[1], way);
    copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, kind->f4C), 0x20);
    quad_colors.texcoords[4] = quad_colors.texcoords[0];
    quad_colors.texcoords[5] = quad_colors.texcoords[1];
    if (shot->f54 == -1) {
        quad_colors.colors[0] = kind->f14 & 0xFFFFFF;
        quad_colors.colors[2] = kind->f14;
    } else if (shot->f4B == 2) {
        quad_colors.colors[0] = shot_colors[shot->f54][0];
        quad_colors.colors[2] = shot_colors[shot->f54][0] | 0x80000000;
    } else {
        quad_colors.colors[0] = shot_colors[shot->f54][1];
        quad_colors.colors[2] = shot_colors[shot->f54][1] | 0x80000000;
    }
    quad_colors.colors[1] = quad_colors.colors[0];
    quad_colors.colors[3] = quad_colors.colors[2];
    quad_colors.colors[4] = quad_colors.colors[0];
    quad_colors.colors[5] = quad_colors.colors[0];
    gs_set_texture(&quad_corners, kind->f40);
    gs_set_blend_mode(&quad_corners, kind->f58, 1, 1);
    draw_buffers_submit(&quad_corners, 6, 1, 1);
}
