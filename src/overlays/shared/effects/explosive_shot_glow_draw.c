/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x44];
    s32 team;
    u8 pad48[4];
    f32 size;
} GlowVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    GlowVars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} GlowMoby;

extern s32 draw_camera;
extern s32 color_cycle_get(s32);
extern void tube_draw(s32 *, vu0_q *, s32, s32, s32, s32, f32);

static __inline__ void scale_axes(vu0_q *out, const vu0_q *axes, GlowVars *vars) {
    out[0] = vu0_scale_xyz(axes[0], vu0_load_x(vars->size));
    out[1] = vu0_scale_xyz(axes[1], vu0_load_x(vars->size));
    out[2] = vu0_scale_xyz(axes[2], vu0_load_x(vars->size));
}

/* Draws the object's glow, its axes scaled by the current size. */
void explosive_shot_glow_draw(GlowMoby *moby) {
    GlowVars *vars = moby->vars;
    vu0_q matrix[4];
    s32 color = 0x30102030;

    scale_axes(matrix, moby->basis, vars);
    matrix[3] = moby->position;
    if (vars->team == 2) {
        color = color_cycle_get(0x30);
    }
    tube_draw(&draw_camera, matrix, 0xE, color, 0xF, 0, 0.0f);
}
