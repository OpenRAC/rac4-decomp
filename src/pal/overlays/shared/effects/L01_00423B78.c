/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct {
    vu0_q corner[4];
    u32 color[4];
    f32 uv[4][2];
    s64 registers[4];
} Quad;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x10];
    s32 alpha;
    f32 size;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x2EF0];
    u8 *view;
} Player;

typedef struct {
    s16 point;
    s16 uv;
} Corner;

f32 D_L01_00221190 = 1.0f;
extern vu0_q D_L01_003A54E0[];
vu0_q *D_L01_0022120C = D_L01_003A54E0;
s32 D_L01_00221210 = 0;
s32 D_L01_00221214 = 1;
s32 D_L01_00221218 = 0;
s32 D_L01_0022121C = 1;
s32 D_L01_00221220 = 0x80;
s32 D_L01_00221224 = 0x2B;
s32 D_L01_00221228 = 0x204080;
extern Player *current_hero;
extern Corner D_L01_003A59E0[][4];
extern f32 D_L01_003A5DE0[][2];
extern s32 D_L00_00222350;
extern u64 func_004495D8(s32, s32);
extern vu0_q func_0047B5F8(vu0_q, s32);
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);

/* A vector turned by the rows of a matrix. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    return vu0_turn(v, m);
}

/* Draws a sphere of 64 quads around an object, a little towards the camera. */
void func_L01_00423B78(Moby *moby) {
    Quad quad;
    vu0_q matrix[3];
    vu0_q offset;
    Vars *vars;
    s32 i, k, n;

    for (n = 3; n != -1; n--) {
    }
    vars = moby->vars;
    quad.registers[1] = func_004495D8(D_L01_00221224, 1);
    quad.registers[2] = 0xFF9000000260;
    quad.registers[3] = (s64)D_L01_00221210 | ((s64)D_L01_00221214 << 2) | ((s64)D_L01_00221218 << 4) | ((s64)D_L01_0022121C << 6)
                      | ((s64)D_L01_00221220 << 32);
    quad.registers[0] = 0;
    qzero_r(&matrix[0]);
    qzero_r(&matrix[1]);
    qzero_r(&matrix[2]);
    *(f32 *)&matrix[0] = vars->size;
    ((f32 *)&matrix[1])[1] = vars->size;
    ((f32 *)&matrix[2])[2] = vars->size * 0.125f;
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = D_L01_00221228 + (vars->alpha << 24);
    offset = vu0_scale_xyz(func_0047B5F8(vars->position, 1), vu0_const_x(0x3E800000));
    for (i = 0; i < 64; i++) {
        for (k = 0; k < 4; k++) {
            quad.corner[k] = vu0_scale_xyz(D_L01_0022120C[D_L01_003A59E0[i][k].point], vu0_load_x(D_L01_00221190));
            quad.uv[k][0] = D_L01_003A5DE0[D_L01_003A59E0[i][k].uv][0];
            quad.uv[k][1] = D_L01_003A5DE0[D_L01_003A59E0[i][k].uv][1];
            quad.corner[k] = turned(quad.corner[k], matrix);
            quad.corner[k] = turned(quad.corner[k], (vu0_q *)(current_hero->view + 0xC0));
            quad.corner[k] = vu0_add_xyz(quad.corner[k], vars->position);
            quad.corner[k] = vu0_add_xyz(quad.corner[k], offset);
        }
        gfx_draw_textured_quad(&D_L00_00222350, &quad, 0, 0);
    }
}
