/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[8];
    vu0_q f70[2];
} Quad;

typedef struct {
    vu0_q direction;
    u8 p10[0x28 - 0x10];
    f32 texture_scroll;
} Vars;

typedef struct {
    u8 p0[0x10];
    vu0_q pos;
    u8 p20[0xAC - 0x20];
    Vars *vars;
} Moby;

f32 turret_shot_inner_overlay_half_width = 0.2f;
f32 turret_shot_wide_overlay_half_width = 0.4f;
f32 turret_shot_ribbon_half_width = 0.1f;
f32 turret_shot_glow_size = 0.3f;
s32 turret_shot_glow_texture = 0x13;
s32 spinning_projectile_glow_texture = 0x2F;
s32 spinning_projectile_core_texture = 0x29;
s32 turret_shot_glow_color = 0x60204080;
s32 turret_shot_ribbon_red = 0xFF;
s32 turret_shot_ribbon_green = 0xFF;
s32 turret_shot_ribbon_blue = 0xFF;
s32 turret_shot_glow_head_alpha = 0xFF;
s32 turret_shot_glow_tail_red = 0xFF;
s32 turret_shot_glow_tail_green = 0xFF;
s32 turret_shot_glow_tail_blue = 0xFF;
s32 turret_shot_glow_tail_alpha = 0x40;
s32 turret_shot_core_red = 0x96;
s32 turret_shot_core_green = 0x20;
s32 turret_shot_core_blue = 10;
s32 turret_shot_core_alpha = 0x40;
s32 turret_shot_halo_tail_red = 0x20;
s32 turret_shot_halo_green = 0x14;
s32 turret_shot_halo_blue = 0x20;
s32 turret_shot_halo_alpha = 0x20;
extern u8 quad_corners[4];
extern const vu0_q camera_eye_position;

extern void quad_init_unit_square(Quad *);
extern void quad_set_texture_state(Quad *, s32, s32, s32);
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);
extern f32 rand_angle(void);
extern void draw_billboard(void *, s32, u32, s32, f32, f32, f32);

static inline vu0_q sum(const vu0_q *a, const vu0_q *b) {
    return vu0_add_xyz(*a, *b);
}

static inline vu0_q cross(const vu0_q *a, const vu0_q *b) {
    return vu0_cross_xyz(*b, *a, *b);
}

static inline void set_edge(vu0_q *v, const vu0_q *at, const vu0_q *side) {
    v[0] = vu0_add_xyz(*at, *side);
    v[1] = vu0_sub_xyz(*at, *side);
}

/* Draws a shot as a layered streak: a scrolling ribbon in two halves along its direction, four narrower ones over it,
   and a glow at its position. */
void turret_shot_draw(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, Moby *shot) {
    Quad quad;
    vu0_q view, beam, near, far, side, offset, start, way, edge, rim;
    Vars *vars = shot->vars;
    s32 i, n;

    for (n = 3; n != -1; n--) {
    }
    quad_init_unit_square(&quad);
    quad_set_texture_state(&quad, spinning_projectile_glow_texture, 0, 0x80);
    quad.color[0] = quad.color[1] = (turret_shot_glow_head_alpha << 24) | (turret_shot_ribbon_blue << 16) | (turret_shot_ribbon_green << 8) | turret_shot_ribbon_red;
    quad.color[2] = quad.color[3] = (turret_shot_glow_tail_alpha << 24) | (turret_shot_glow_tail_blue << 16) | (turret_shot_glow_tail_green << 8) | turret_shot_glow_tail_red;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i * 2] -= vars->texture_scroll;
        if (quad.uv[i * 2] <= 7.0f) {
            quad.uv[i * 2] += 7.0f;
        }
    }
    vars->texture_scroll += 0.1f;
    if (vars->texture_scroll >= 4.0f) {
        vars->texture_scroll -= 4.0f;
    }
    side = vu0_resize_at(&vars->direction, -0.17f);
    offset = shot->pos;
    start = vu0_add_xyz(offset, side);
    view = vu0_sub_xyz(offset, camera_eye_position);
    side = vu0_resize_at_slot(&vars->direction, -4.0f);
    beam = side;
    offset = beam;
    side = cross(&offset, &view);
    far = sum(&start, &offset);
    way = vu0_resize_at(&side, turret_shot_ribbon_half_width);
    side = way;
    set_edge(&quad.v[0], &shot->pos, &side);
    set_edge(&quad.v[2], &far, &side);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    quad.color[0] = quad.color[2];
    quad.color[1] = quad.color[3];
    quad.color[2] = quad.color[3] = 0x801010;
    quad.v[0] = quad.v[2];
    quad.v[1] = quad.v[3];
    quad.v[2] = vu0_add_xyz(quad.v[2], beam);
    quad.v[3] = vu0_add_xyz(quad.v[3], beam);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    quad_set_texture_state(&quad, spinning_projectile_core_texture, 1, 0x80);
    quad.color[0] = quad.color[1] = (turret_shot_core_alpha << 24) | (turret_shot_core_blue << 16) | (turret_shot_core_green << 8) | turret_shot_core_red;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    quad.color[2] = quad.color[3] = (turret_shot_core_blue << 16) | (turret_shot_core_green << 8) | turret_shot_core_red;
    way = vu0_resize_at(&side, turret_shot_inner_overlay_half_width);
    side = way;
    set_edge(&quad.v[0], &shot->pos, &side);
    far = vu0_add_xyz(shot->pos, beam);
    far = vu0_add_xyz(far, beam);
    set_edge(&quad.v[2], &far, &side);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    quad.color[0] = quad.color[1] = (turret_shot_core_alpha << 24) | (turret_shot_core_blue << 16) | (turret_shot_core_green << 8) | turret_shot_core_red;
    quad.color[2] = quad.color[3] = (turret_shot_core_blue << 16) | (turret_shot_core_green << 8) | turret_shot_core_red;
    way = vu0_resize_at(&side, turret_shot_wide_overlay_half_width);
    side = way;
    way = vu0_resize_at(&vars->direction, -0.1f);
    near = way;
    near = vu0_add_xyz(shot->pos, near);
    set_edge(&quad.v[0], &near, &side);
    far = vu0_add_xyz(near, beam);
    far = vu0_add_xyz(far, beam);
    set_edge(&quad.v[2], &far, &side);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    quad.color[0] = quad.color[1] = (turret_shot_halo_alpha << 24) | (turret_shot_halo_blue << 16) | (turret_shot_halo_green << 8) | turret_shot_core_red;
    quad.color[2] = quad.color[3] = (turret_shot_halo_blue << 16) | (turret_shot_halo_green << 8) | turret_shot_halo_tail_red;
    way = vu0_resize_at(&side, turret_shot_wide_overlay_half_width);
    edge = way;
    way = vu0_resize_at(&vars->direction, -0.1f);
    near = way;
    near = vu0_add_xyz(shot->pos, near);
    set_edge(&quad.v[0], &near, &edge);
    far = vu0_add_xyz(near, beam);
    far = vu0_add_xyz(far, beam);
    set_edge(&quad.v[2], &far, &edge);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    quad.color[0] = quad.color[1] = 0x40FFFFFF;
    quad.color[2] = quad.color[3] = (turret_shot_core_blue << 16) | (turret_shot_core_green << 8) | turret_shot_core_red;
    way = vu0_resize_at(&edge, turret_shot_inner_overlay_half_width);
    rim = way;
    set_edge(&quad.v[0], &shot->pos, &rim);
    way = vu0_resize_at(&vars->direction, -0.6f);
    offset = way;
    far = vu0_add_xyz(shot->pos, offset);
    far = vu0_add_xyz(far, offset);
    set_edge(&quad.v[2], &far, &rim);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    draw_billboard(&shot->pos, turret_shot_glow_texture, turret_shot_glow_color, 1, turret_shot_glow_size, 0.08f, rand_angle());
}
