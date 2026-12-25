/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xD0 - 0x20];
    vu0_q fD0;
    vu0_q fE0;
} BarrierPartner;

typedef struct {
    u8 pad0[8];
    f32 f8;
    u8 padC[0x1C - 0xC];
    s32 f1C;
    u8 pad20[0x30 - 0x20];
    BarrierPartner *f30;
} BarrierVars;

typedef struct {
    u8 pad0[0xAC];
    BarrierVars *fAC;
} BarrierMoby;

typedef struct {
    f32 u;
    f32 v;
} TexCoord;

extern s32 game_frame_count;
extern vu0_q *D_00222590[1];
extern u32 *D_00222594[1];
extern TexCoord *D_00222598[1];
extern TexCoord D_00388940[][4];
extern u32 team_colors[][2];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit_quad(void *, s32);

static __inline__ const TexCoord *corners(s32 index) {
    return D_00388940[index];
}

/* Draws a glowing strip along the object's target twice, with two textures that move along it, in the colour of its team. */
void func_L41_00449608(BarrierMoby *object) {
    BarrierVars *vars = object->fAC;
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

    gs_set_texture(D_00222590, 0x4D);
    period = 180;
    scale = vu0_load_x(vars->f8);
    side = vu0_scale_xyz(vars->f30->fE0, scale);
    up = vu0_scale_xyz(vars->f30->fD0, scale);
    position = vu0_add_xyz(vars->f30->f10, side);
    edge = position;
    edge = vu0_add_xyz(edge, up);
    D_00222590[0][0] = edge;
    position = vu0_sub_xyz(position, up);
    D_00222590[0][1] = position;
    position = vars->f30->f10;
    edge = position;
    edge = vu0_add_xyz(edge, up);
    D_00222590[0][2] = edge;
    position = vu0_sub_xyz(position, up);
    D_00222590[0][3] = position;
    color[0] = (team_colors[vars->f1C][0] & 0xFFFFFF) | 0x1F000000;
    color[1] = (team_colors[vars->f1C][1] & 0xFFFFFF) | 0x1F000000;
    v = (f32)(game_frame_count % period) / (f32)period;
    gs_set_blend_mode(D_00222590, 1, 1, 1);
    shade = color[1];
    D_00222594[0][0] = shade;
    D_00222594[0][1] = shade;
    D_00222594[0][2] = shade;
    D_00222594[0][3] = shade;
    from = corners(3);
    for (i = 0; i < 4; i++) {
        D_00222598[0][i].u = from->u + 0.0f;
        D_00222598[0][i].v = from->v + v;
        from++;
    }
    draw_buffers_submit_quad(D_00222590, 1);
    back = corners(4);
    for (i = 0; i < 4; i++) {
        D_00222598[0][i].u = back->u + 0.0f;
        D_00222598[0][i].v = back->v + v;
        back++;
    }
    draw_buffers_submit_quad(D_00222590, 1);
}
