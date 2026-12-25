/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    vu0_q m[4];
    s32 color[4];
    f32 uv[4][2];
    s64 f70;
    u64 texture;
    s64 clamp;
    s64 alpha;
} Quad;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x30 - 0x20];
    f32 radius;
    u8 pad34[0x3E - 0x34];
    s16 fade;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0xC0];
    vu0_q matrix[4];
} Orientation;

typedef struct {
    u8 pad0[0x2EF0];
    Orientation *orientation;
} Hero;

s32 D_00221874 = 0x2B;
s32 D_00221860 = 0;
s32 D_00221864 = 1;
s32 D_00221868 = 0;
s32 D_0022186C = 1;
s32 D_00221870 = 0x80;
s32 D_00221878 = 0x204080;
extern vu0_q D_003A8B40[];
vu0_q *D_0022185C = D_003A8B40;
f32 D_00221820 = 0.25f;
extern Hero *current_hero;
extern s16 D_003A9040[64][4][2];
extern f32 D_003A9440[][2];
extern s32 quad_corners;
extern u64 func_00448F98(s32, s32);
extern vu0_q func_0047ACC0(vu0_q, s32);
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);

/* Draws the outer shock dome of an explosion: 64 textured quads scaled by the moby's radius,
   faded by its alpha and turned to the hero's up direction. */
void func_L01_00465690(Moby *moby) {
    Quad quad;
    vu0_q scale[3];
    vu0_q lift;
    Vars *vars;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 color;

    for (n = 3; n != -1; n--)
        ;
    vars = moby->vars;
    quad.texture = func_00448F98(D_00221874, 1);
    quad.alpha = D_00221860 | ((s64)D_00221864 << 2) | ((s64)D_00221868 << 4) | ((s64)D_0022186C << 6)
                 | ((s64)D_00221870 << 32);
    quad.clamp = 0xFF9000000260LL;
    quad.f70 = 0;
    qzero_r(&scale[0]);
    qzero_r(&scale[1]);
    qzero_r(&scale[2]);
    ((f32 *)&scale[0])[0] = vars->radius * 2.0f;
    ((f32 *)&scale[1])[1] = vars->radius * 2.0f;
    ((f32 *)&scale[2])[2] = vars->radius * 0.25f;
    color = D_00221878 + (vars->fade << 24);
    quad.color[3] = color;
    quad.color[2] = color;
    quad.color[1] = color;
    quad.color[0] = color;
    lift = vu0_scale_lit(func_0047ACC0(vars->position, 1), 0.25f);
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 4; j++) {
            k = D_003A9040[i][j][1];
            quad.m[j] = vu0_scale_xyz(D_0022185C[D_003A9040[i][j][0]], vu0_load_x(D_00221820));
            quad.uv[j][0] = D_003A9440[k][0];
            quad.uv[j][1] = D_003A9440[k][1];
            quad.m[j] = vu0_turn(quad.m[j], scale);
            quad.m[j] = vu0_turn(quad.m[j], current_hero->orientation->matrix);
            quad.m[j] = vu0_add_xyz(quad.m[j], vars->position);
            quad.m[j] = vu0_add_xyz(quad.m[j], lift);
        }
        gfx_draw_textured_quad(&quad_corners, &quad, 0, 0);
    }
}
