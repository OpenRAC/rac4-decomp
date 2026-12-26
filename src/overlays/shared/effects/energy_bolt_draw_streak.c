/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    f32 u;
    f32 v;
} Uv;

typedef struct {
    vu0_q v[4];
    s32 color[4];
    Uv uv[4];
    s64 regs[4];
} Quad;

typedef struct {
    vu0_q direction;
    u8 pad10[0x28 - 0x10];
    f32 scroll;
    u8 pad2C[0x34 - 0x2C];
    u8 f34;
    f32 streak_length;
} EnergyBoltVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    EnergyBoltVars *vars;
} Moby;

extern u8 quad_corners[4];
extern vu0_q camera_position;
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);
extern void draw_billboard(void *, s32, u32, s32, f32, f32, f32);
extern f32 rand_angle(void);
extern void quad_init_unit_square(Quad *);
extern void quad_set_texture_state(Quad *, s32, s32, s32);

/* Draws the streak of an energy bolt: a scrolling strip behind the head, a second one that fades out, two strips in the
   given colors and a glow at the head. The streak is at most four units long. The first parameter is not used. */
void energy_bolt_draw_streak(void *unused, u32 head_color, u32 tail_color, Moby *moby) {
    Quad quad;
    EnergyBoltVars *vars = moby->vars;
    vu0_q way;
    vu0_q base;
    vu0_q from_camera;
    vu0_q tail;
    vu0_q far_end;
    vu0_q side;
    s32 i;

    {
        s32 n;

        for (n = 3; n != -1; n--) {
        }
    }
    quad_init_unit_square(&quad);
    quad_set_texture_state(&quad, 0x2F, 0, 0x80);
    quad.color[1] = -1;
    quad.color[3] = 0x40FFFFFF;
    quad.color[2] = 0x40FFFFFF;
    quad.color[0] = -1;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i].u -= vars->scroll;
        if (quad.uv[i].u <= 7.0f) {
            quad.uv[i].u += 7.0f;
        }
    }
    vars->scroll += 0.1f;
    if (vars->scroll >= 4.0f) {
        vars->scroll -= 4.0f;
    }
    way = vu0_resize_at(&vars->direction, -0.17f);
    way = vu0_add_xyz(moby->position, way);
    from_camera = vu0_sub_xyz(moby->position, camera_position);
    if (vars->f34 != 0 && vars->streak_length < 4.0f) {
        tail = vu0_resize_at(&vars->direction, -vars->streak_length);
    } else {
        tail = vu0_resize_at(&vars->direction, -4.0f);
    }
    far_end = vu0_add_xyz(way, tail);
    side = vu0_cross_xyz(from_camera, tail, from_camera);
    side = vu0_resize_at(&side, 0.1f);
    quad.v[0] = vu0_add_xyz(moby->position, side);
    quad.v[1] = vu0_sub_xyz(moby->position, side);
    quad.v[2] = vu0_add_xyz(far_end, side);
    quad.v[3] = vu0_sub_xyz(far_end, side);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    quad.color[0] = quad.color[2];
    quad.color[1] = quad.color[3];
    quad.color[3] = 0x801010;
    quad.color[2] = 0x801010;
    quad.v[0] = quad.v[2];
    quad.v[1] = quad.v[3];
    quad.v[2] = vu0_add_xyz(quad.v[2], tail);
    quad.v[3] = vu0_add_xyz(quad.v[3], tail);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    quad_set_texture_state(&quad, 0x29, 1, 0x80);
    quad.color[1] = head_color;
    quad.color[0] = head_color;
    quad.uv[0].u = 0.0f;
    quad.uv[0].v = 0.0f;
    quad.uv[1].u = 0.0f;
    quad.uv[1].v = 1.0f;
    quad.uv[2].u = 1.0f;
    quad.uv[2].v = 0.0f;
    quad.uv[3].u = 1.0f;
    quad.uv[3].v = 1.0f;
    quad.color[3] = tail_color;
    quad.color[2] = tail_color;
    side = vu0_resize_at(&side, 0.2f);
    quad.v[0] = vu0_add_xyz(moby->position, side);
    quad.v[1] = vu0_sub_xyz(moby->position, side);
    far_end = vu0_add_xyz(moby->position, tail);
    far_end = vu0_add_xyz(far_end, tail);
    quad.v[2] = vu0_add_xyz(far_end, side);
    quad.v[3] = vu0_sub_xyz(far_end, side);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    quad.color[1] = head_color;
    quad.color[3] = tail_color;
    quad.color[0] = head_color;
    quad.color[2] = tail_color;
    way = vu0_resize_at(&side, 0.4f);
    side = way;
    way = vu0_resize_at(&vars->direction, -0.1f);
    base = vu0_add_xyz(moby->position, way);
    quad.v[0] = vu0_add_xyz(base, side);
    quad.v[1] = vu0_sub_xyz(base, side);
    far_end = vu0_add_xyz(base, tail);
    far_end = vu0_add_xyz(far_end, tail);
    quad.v[2] = vu0_add_xyz(far_end, side);
    quad.v[3] = vu0_sub_xyz(far_end, side);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    draw_billboard(&moby->position, 0x13, 0x60804020, 1, 0.3f, 0.08f, rand_angle());
}
