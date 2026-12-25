/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    vu0_q m[4];
    s32 color[4];
    f32 uv[4][2];
    u64 x70;
    u64 tex;
    u64 alpha;
    u64 flags;
} Quad;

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

f32 D_00221820 = 0.25f;
s32 D_0022185C = 0x3A8B40;
s32 D_00221860 = 0;
s32 D_00221864 = 1;
s32 D_00221868 = 0;
s32 D_0022186C = 1;
s32 D_00221870 = 0x80;
s32 D_00221874 = 0x2B;
s32 D_00221878 = 0x204080;
extern Corner D_003A9040[][4];
extern f32 D_003A9440[][2];
extern Hero *current_hero;
extern s32 quad_corners[2];
extern u64 func_00448F98(s32, s32);
extern vu0_q func_0047ACC0(vu0_q, s32);
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);

/* Draws the blast ring: 64 quads of a ring mesh, scaled by the blast's size, turned with the hero
   and lifted a little against gravity. */
void func_L01_00465918(Moby *moby) {
    Quad quad;
    vu0_q scale[3];
    vu0_q up;
    Blast *blast;
    s32 rgba;
    s32 i, j, n;

    for (n = 3; n != -1; n--) {
    }
    blast = moby->blast;
    quad.tex = func_00448F98(D_00221874, 1);
    quad.flags = (u64)D_00221860 | ((u64)D_00221864 << 2) | ((u64)D_00221868 << 4) | ((u64)D_0022186C << 6)
                 | ((u64)D_00221870 << 32);
    quad.alpha = 0xFF9000000260L;
    qzero_r(&scale[0]);
    qzero_r(&scale[1]);
    qzero_r(&scale[2]);
    quad.x70 = 0;
    ((f32 *)&scale[0])[0] = blast->size;
    ((f32 *)&scale[1])[1] = blast->size;
    ((f32 *)&scale[2])[2] = blast->size * 0.125f;
    rgba = D_00221878 + (blast->alpha << 24);
    quad.color[3] = rgba;
    quad.color[2] = rgba;
    quad.color[1] = rgba;
    quad.color[0] = rgba;
    up = vu0_scale_xyz(func_0047ACC0(blast->position, 1), vu0_const_x(0x3E800000));
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 4; j++) {
            quad.m[j] = vu0_scale_xyz(((vu0_q *)D_0022185C)[D_003A9040[i][j].vertex], vu0_load_x(D_00221820));
            quad.uv[j][0] = D_003A9440[D_003A9040[i][j].uv][0];
            quad.uv[j][1] = D_003A9440[D_003A9040[i][j].uv][1];
            quad.m[j] = vu0_turn(quad.m[j], scale);
            quad.m[j] = vu0_turn(quad.m[j], (vu0_q *)(current_hero->frame + 0xC0));
            quad.m[j] = vu0_add_xyz(quad.m[j], blast->position);
            quad.m[j] = vu0_add_xyz(quad.m[j], up);
        }
        gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    }
}
