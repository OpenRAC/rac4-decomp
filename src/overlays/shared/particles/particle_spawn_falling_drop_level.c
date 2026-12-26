/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    vu0_q velocity;
    s32 rgba_start;
    s32 rgba_end;
    s16 life_start;
    s16 kind;
    f32 size_start;
} Vars;
extern f32 frame_load_ratio;
extern u8 *falling_drop_particle_textures[];
extern s32 rand_below(s32);
extern u8 *particle_alloc(s32);
extern s32 random_next_int(void);

/* Spawns a falling drop particle. */
u8 *particle_spawn_falling_drop_level(vu0_q *position, vu0_q *velocity, s32 rgba, s32 rgba_end, f32 size, s32 life, s32 kind) {
    u8 *particle;
    Vars *vars;
    u8 *texture_entry;

    if (life == 0) {
        return 0;
    }
    if (0.9f < frame_load_ratio) {
        if (rand_below(3) == 0) {
            return 0;
        }
    }
    if (0.95f < frame_load_ratio) {
        if (rand_below(2) == 0) {
            return 0;
        }
    }
    if (1.0f < frame_load_ratio) {
        if (rand_below(1) == 0) {
            return 0;
        }
    }
    particle = particle_alloc(16);
    if (particle != 0) {
        *(vu0_q *)(particle + 16) = *position;
        *(s32 *)(particle + 4) = rgba;
        particle[1] = 0;
        *(f32 *)(particle + 12) = size;
        particle[9] = 68;
        particle[3] = 68;
        particle[8] = random_next_int();
        texture_entry = falling_drop_particle_textures[0] + kind;
        if (kind == 3) {
            texture_entry = falling_drop_particle_textures[0];
        }
        vars = (Vars *)(particle + 32);
        particle[2] = *texture_entry;
        *(s16 *)(particle + 10) = life;
        vars->life_start = life;
        vars->size_start = size;
        vars->rgba_start = rgba;
        vars->rgba_end = rgba_end;
        vars->kind = kind;
        vars->velocity = *velocity;
        vars->velocity = vu0_set_w(vars->velocity, vu0_w_float(vu0_lane_z(*position) - 0.5f));
    }
    return particle;
}
