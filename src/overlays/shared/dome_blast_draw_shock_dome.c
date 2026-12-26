/* cflags: -mvu0-use-vf0-vf5 */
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
    s64 f70;
    u64 texture;
    s64 clamp;
    s64 alpha;
} TexturedQuad;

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

s32 dome_blast_texture_id = 0x2B;
s32 dome_blast_blend_a = 0;
s32 dome_blast_blend_b = 1;
s32 dome_blast_blend_c = 0;
s32 dome_blast_blend_d = 1;
s32 dome_blast_blend_fix = 0x80;
s32 dome_blast_color = 0x204080;
extern vu0_q dome_blast_quad_vertices_array[];
vu0_q *dome_blast_quad_vertices = dome_blast_quad_vertices_array;
f32 dome_blast_scale = 0.25f;
extern Hero *current_hero;
extern s16 dome_blast_corners[64][4][2];
extern f32 dome_blast_texture_coords[][2];
extern s32 quad_corners;
extern u64 texture_cache_get_tex0(s32, s32);
extern vu0_q gravity_get_direction(vu0_q, s32);
extern void gfx_draw_textured_quad(void *, TexturedQuad *, vu0_q *, s32);

/* Draws the outer shock dome of an explosion: 64 textured quads scaled by the moby's radius,
   faded by its alpha and turned to the hero's up direction. */
void dome_blast_draw_shock_dome(Moby *moby) {
    TexturedQuad quad;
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
    quad.texture = texture_cache_get_tex0(dome_blast_texture_id, 1);
    quad.alpha = dome_blast_blend_a | ((s64)dome_blast_blend_b << 2) | ((s64)dome_blast_blend_c << 4) | ((s64)dome_blast_blend_d << 6)
                 | ((s64)dome_blast_blend_fix << 32);
    quad.clamp = 0xFF9000000260LL;
    quad.f70 = 0;
    qzero_r(&scale[0]);
    qzero_r(&scale[1]);
    qzero_r(&scale[2]);
    ((f32 *)&scale[0])[0] = vars->radius * 2.0f;
    ((f32 *)&scale[1])[1] = vars->radius * 2.0f;
    ((f32 *)&scale[2])[2] = vars->radius * 0.25f;
    color = dome_blast_color + (vars->fade << 24);
    quad.color[3] = color;
    quad.color[2] = color;
    quad.color[1] = color;
    quad.color[0] = color;
    lift = vu0_scale_lit(gravity_get_direction(vars->position, 1), 0.25f);
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 4; j++) {
            k = dome_blast_corners[i][j][1];
            quad.m[j] = vu0_scale_xyz(dome_blast_quad_vertices[dome_blast_corners[i][j][0]], vu0_load_x(dome_blast_scale));
            quad.uv[j][0] = dome_blast_texture_coords[k][0];
            quad.uv[j][1] = dome_blast_texture_coords[k][1];
            quad.m[j] = vu0_turn(quad.m[j], scale);
            quad.m[j] = vu0_turn(quad.m[j], current_hero->orientation->matrix);
            quad.m[j] = vu0_add_xyz(quad.m[j], vars->position);
            quad.m[j] = vu0_add_xyz(quad.m[j], lift);
        }
        gfx_draw_textured_quad(&quad_corners, &quad, 0, 0);
    }
}
