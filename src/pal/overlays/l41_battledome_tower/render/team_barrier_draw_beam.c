/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xD0 - 0x20];
    vu0_q fD0;
    vu0_q fE0;
} BarrierPartner;

typedef struct {
    u8 pad0[8];
    f32 beam_width;
    u8 padC[0x1C - 0xC];
    s32 team;
    u8 pad20[0x30 - 0x20];
    BarrierPartner *beam_moby;
} TeamBarrierVars;

typedef struct {
    u8 pad0[0xAC];
    TeamBarrierVars *vars;
} Moby;

typedef struct {
    f32 u;
    f32 v;
} TexCoord;

extern s32 game_frame_count;
extern vu0_q *quad_corners[1];
extern u32 *quad_colors[1];
extern TexCoord *quad_uvs[1];
extern TexCoord quad_texcoord_sets[][4];
extern u32 team_colors[][2];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void draw_buffers_submit_quad_pal(void *, s32);

static __inline__ const TexCoord *corners(s32 index) {
    return quad_texcoord_sets[index];
}

/* Draws a glowing strip along the object's target twice, with two textures that move along it, in the colour of its team. */
void team_barrier_draw_beam(Moby *object) {
    TeamBarrierVars *vars = object->vars;
    vu0_q side;
    vu0_q up;
    vu0_q position;
    vu0_q edge;
    u32 color[2];
    s32 period;
    u32 shade;
    const TexCoord *from;
    const TexCoord *back;
    vu0_q scale;
    f32 v;
    s32 i;

    gs_set_texture_pal(quad_corners, 0x4D);
    period = 150;
    scale = vu0_load_x(vars->beam_width);
    side = vu0_scale_xyz(vars->beam_moby->fE0, scale);
    up = vu0_scale_xyz(vars->beam_moby->fD0, scale);
    position = vu0_add_xyz(vars->beam_moby->position, side);
    edge = position;
    edge = vu0_add_xyz(edge, up);
    quad_corners[0][0] = edge;
    position = vu0_sub_xyz(position, up);
    quad_corners[0][1] = position;
    position = vars->beam_moby->position;
    edge = position;
    edge = vu0_add_xyz(edge, up);
    quad_corners[0][2] = edge;
    position = vu0_sub_xyz(position, up);
    quad_corners[0][3] = position;
    color[0] = (team_colors[vars->team][0] & 0xFFFFFF) | 0x1F000000;
    color[1] = (team_colors[vars->team][1] & 0xFFFFFF) | 0x1F000000;
    v = (f32)(game_frame_count % period) / (f32)period;
    gs_set_blend_mode(quad_corners, 1, 1, 1);
    shade = color[1];
    quad_colors[0][0] = shade;
    quad_colors[0][1] = shade;
    quad_colors[0][2] = shade;
    quad_colors[0][3] = shade;
    from = corners(3);
    for (i = 0; i < 4; i++) {
        quad_uvs[0][i].u = from->u + 0.0f;
        quad_uvs[0][i].v = from->v + v;
        from++;
    }
    draw_buffers_submit_quad_pal(quad_corners, 1);
    back = corners(4);
    for (i = 0; i < 4; i++) {
        quad_uvs[0][i].u = back->u + 0.0f;
        quad_uvs[0][i].v = back->v + v;
        back++;
    }
    draw_buffers_submit_quad_pal(quad_corners, 1);
}
