/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x20];
    f32 spin_phase;
    u8 pad24[8];
    f32 f2C;
    u8 pad30[0xB];
    u8 f3B;
    u8 pad3C[4];
    f32 f40;
    f32 f44;
    f32 f48;
    u8 pad4C[0x44];
    s32 f90;
    u8 pad94[8];
    u32 color;
} StraightShotVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    u8 pad24[0x88];
    StraightShotVars *vars;
} Moby;

extern s32 *hero_count_ptr;
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern f32 angle_add(f32, f32);
extern void draw_billboard(const f32 *, s32, u32, s32, f32, f32, f32);
extern void straight_shot_draw_streak(Moby *, f32, f32);
extern void straight_shot_draw_laser(Moby *, f32);

/* Whether the shot's flag byte is clear. */
static __inline__ s32 at_rest(StraightShotVars *vars) {
    u8 clear = !vars->f3B;
    return clear;
}

/* Nonzero when a single view sees the shot and its flag byte is clear. */
static __inline__ s64 in_view(Moby *moby, StraightShotVars *vars) {
    s64 seen = 0;

    if (*hero_count_ptr == 1 && camera_test_sphere(vu0_set_w(moby->position, vu0_w_bits(0x3F000000)), 12.0f, 0) != -1) {
        seen = at_rest(vars);
    }
    return seen;
}

/* Draws the glow of a flying shot: several billboards spun by a phase, fewer when it is not in view, and starts the
   flare when the shot has lived long enough. Does nothing for a removed moby. */
void straight_shot_draw_glow(Moby *moby) {
    StraightShotVars *vars;

    if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD) {
        return;
    }
    vars = moby->vars;
    if (in_view(moby, vars) & 0xFF) {
        draw_billboard((const f32 *)&moby->position, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, angle_add(-vars->spin_phase * 1.5f, 0.0f));
        draw_billboard((const f32 *)&moby->position, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, vars->spin_phase * 0.5f);
        draw_billboard((const f32 *)&moby->position, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, angle_add(vars->spin_phase * 2.5f, 0.0f));
        draw_billboard((const f32 *)&moby->position, 0x31, 0x10007FFF, 1, 0.5f, 0.08f, vars->spin_phase * 0.5f);
        draw_billboard((const f32 *)&moby->position, 0x31, 0x10007FFF, 1, 0.5f, 0.08f, vars->spin_phase * -0.5f);
        draw_billboard((const f32 *)&moby->position, 0x2F, 0x507F7F7F, 1, 0.2f, 0.08f, vars->f48);
    } else if (!vars->f3B) {
        draw_billboard((const f32 *)&moby->position, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, angle_add(-vars->spin_phase * 1.5f, 0.0f));
        draw_billboard((const f32 *)&moby->position, 0x39, 0x207F7F7F, 1, 0.75f, 0.08f, vars->spin_phase * 0.5f);
    } else if (vars->color == 0) {
        u32 color = (moby->alpha >> 1) << 24 | 0xCF8030;
        draw_billboard((const f32 *)&moby->position, 0x31, color, 1, 0.75f, 0.08f, angle_add(-vars->spin_phase * 1.5f, 0.0f));
        draw_billboard((const f32 *)&moby->position, 0x31, color, 1, 0.75f, 0.08f, vars->spin_phase * 0.5f);
    } else {
        u32 color = (moby->alpha >> 1) << 24 | (vars->color & 0xFFFFFF);
        draw_billboard((const f32 *)&moby->position, 0x31, color, 1, 0.75f, 0.08f, angle_add(-vars->spin_phase * 1.5f, 0.0f));
        draw_billboard((const f32 *)&moby->position, 0x31, color, 1, 0.75f, 0.08f, vars->spin_phase * 0.5f);
    }
    if (vars->f2C > 2.0f) {
        straight_shot_draw_streak(moby, vars->f40, vars->f44);
        if (vars->f90 == 0) {
            straight_shot_draw_laser(moby, vars->f40);
        }
    }
}
