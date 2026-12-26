/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q m[4];
    s32 color[4];
    f32 uv[4][2];
    u64 x70;
    u64 tex;
    u64 alpha;
    u64 flags;
} TexturedQuad;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x10];
    f32 size;
    u8 pad34[0x3E - 0x34];
    s16 alpha;
} Blast;

typedef struct {
    u8 pad0[0xAC];
    Blast *blast;
} Moby;

typedef struct {
    u8 pad0[0x2EF0];
    u8 *frame;
} Hero;

typedef struct {
    s16 vertex;
    s16 uv;
} Corner;

f32 dome_blast_scale = 0.25f;
s32 dome_blast_quad_vertices = 0x3A8B40;
s32 dome_blast_blend_a = 0;
s32 dome_blast_blend_b = 1;
s32 dome_blast_blend_c = 0;
s32 dome_blast_blend_d = 1;
s32 dome_blast_blend_fix = 0x80;
s32 dome_blast_texture_id = 0x2B;
s32 dome_blast_color = 0x204080;
extern Corner dome_blast_corners[][4];
extern f32 dome_blast_texture_coords[][2];
extern Hero *current_hero;
extern s32 quad_corners[2];
extern u64 texture_cache_get_tex0(s32, s32);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern void gfx_draw_textured_quad(void *, TexturedQuad *, vu0_q *, s32);

/* Draws the blast ring: 64 quads of a ring mesh, scaled by the blast's size, turned with the hero
   and lifted a little against gravity. */
void dome_blast_draw_ring(Moby *moby) {
    TexturedQuad quad;
    vu0_q scale[3];
    vu0_q up;
    Blast *blast;
    s32 rgba;
    s32 i, j, n;

    for (n = 3; n != -1; n--) {
    }
    blast = moby->blast;
    quad.tex = texture_cache_get_tex0(dome_blast_texture_id, 1);
    quad.flags = (u64)dome_blast_blend_a | ((u64)dome_blast_blend_b << 2) | ((u64)dome_blast_blend_c << 4) | ((u64)dome_blast_blend_d << 6)
                 | ((u64)dome_blast_blend_fix << 32);
    quad.alpha = 0xFF9000000260L;
    qzero_r(&scale[0]);
    qzero_r(&scale[1]);
    qzero_r(&scale[2]);
    quad.x70 = 0;
    ((f32 *)&scale[0])[0] = blast->size;
    ((f32 *)&scale[1])[1] = blast->size;
    ((f32 *)&scale[2])[2] = blast->size * 0.125f;
    rgba = dome_blast_color + (blast->alpha << 24);
    quad.color[3] = rgba;
    quad.color[2] = rgba;
    quad.color[1] = rgba;
    quad.color[0] = rgba;
    up = vu0_scale_xyz(gravity_get_direction(blast->position, 1), vu0_const_x(0x3E800000));
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 4; j++) {
            quad.m[j] = vu0_scale_xyz(((vu0_q *)dome_blast_quad_vertices)[dome_blast_corners[i][j].vertex], vu0_load_x(dome_blast_scale));
            quad.uv[j][0] = dome_blast_texture_coords[dome_blast_corners[i][j].uv][0];
            quad.uv[j][1] = dome_blast_texture_coords[dome_blast_corners[i][j].uv][1];
            quad.m[j] = vu0_turn(quad.m[j], scale);
            quad.m[j] = vu0_turn(quad.m[j], (vu0_q *)(current_hero->frame + 0xC0));
            quad.m[j] = vu0_add_xyz(quad.m[j], blast->position);
            quad.m[j] = vu0_add_xyz(quad.m[j], up);
        }
        gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    }
}
