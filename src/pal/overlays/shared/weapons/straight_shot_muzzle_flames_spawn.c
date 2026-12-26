/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q position;
    u8 pad10[0x38];
    void *path;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q row[3];
} Moby;

extern s32 D_L00_00222390[2];
extern u8 *particle_texture_table[];

extern s32 player_update_effect_detail_rating(void *);
extern vu0_q vector_random_components_in_range(f32, f32);
extern s32 rand_below_pal(s32);
extern u8 *particle_spawn_falling_flame(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* The place behind an object where the trail starts, and the way it takes. */
static __inline__ void aim(vu0_q *point, vu0_q *step, const vu0_q *axes, vu0_q start) {
    point[0] = start;
    point[0] = vu0_add_xyz(point[0], vu0_scale_xyz(axes[1], vu0_lit_x(-0.1f)));
    point[0] = vu0_add_xyz(point[0], vu0_scale_xyz(axes[2], vu0_lit_x(0.15f)));
    step[0] = axes[2];
    step[0] = vu0_scale_xyz(step[0], vu0_lit_x(-0.033333335f));
}

/* Lays a trail of sparks behind an object. */
void straight_shot_muzzle_flames_spawn(Moby *moby) {
    f32 size = 0.2f;
    Vars *vars = moby->vars;
    s32 count = 9;
    vu0_q point[1], step;
    s32 i;
    u8 *part;

    aim(point, &step, moby->row, vars->position);
    if (vars->path != 0) {
        count = player_update_effect_detail_rating(vars->path) * 2 - 1;
    }
    for (i = 0; i < count; i++) {
        vu0_q near[1];
        vu0_q offset = vector_random_components_in_range(0.0f, 0.15f);
        s32 spin;
        f32 scale;

        near[0] = vu0_add_xyz(point[0], offset);
        spin = rand_below_pal(0xFF);
        scale = size * 210000.0f;
        particle_spawn_falling_flame(near, (vu0_q *)D_L00_00222390, 3, 0x808080, spin, 0x7F, 0x7F, scale, scale, 0.0f, 1);
        part = particle_spawn_falling_flame(point, (vu0_q *)D_L00_00222390, 3, 0x203080, spin, 0x10, 0x10, 262500.0f, 262500.0f, 0.0f, 1);
        if (part != 0) {
            part[2] = *particle_texture_table[53];
        }
        point[0] = vu0_add_xyz(point[0], step);
    }
}
