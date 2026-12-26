/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q velocity;
    s32 rgba_start;
    s32 rgba_end;
    u8 b18;
    u8 b19;
    u8 b1A;
    u8 b1B;
    f32 size_start;
} Vars;

extern f32 D_002212E8;
extern f32 D_002212EC;
extern u8 *random_velocity_particle_textures[];
extern u8 *particle_alloc(s32);
extern s32 rand_below(s32);
extern s32 random_next_int(void);
extern f32 rand_range(f32, f32);

/* Spawns a particle with a random velocity of the given length added to the direction. */
u8 *particle_spawn_random_velocity(vu0_q *position, vu0_q *velocity, s32 rgba, s32 rgba_end, s32 life, s32 b18, s32 b1A, s32 b19, f32 size, f32 length) {
    u8 *particle;
    Vars *vars;
    f32 x, y, z;
    vu0_q offset;

    if (life == 0) {
        return 0;
    }
    if (0.85f < D_002212E8 || 0.85f < D_002212EC) {
        if (rand_below(3) == 0) {
            return 0;
        }
    }
    if (0.9f < D_002212E8 || 0.9f < D_002212EC) {
        if (rand_below(2) == 0) {
            return 0;
        }
    }
    if (1.0f < D_002212E8 || 1.0f < D_002212EC) {
        if (rand_below(1) == 0) {
            return 0;
        }
    }

    particle = particle_alloc(0xB);
    if (particle != 0) {
        *(vu0_q *)(particle + 0x10) = *position;
        *(s32 *)(particle + 4) = rgba;
        particle[9] = 0xA4;
        particle[3] = rand_below(0x64) < 0x14 ? 0x44 : 0x48;
        particle[1] = 0;
        vars = (Vars *)(particle + 0x20);
        *(s32 *)(particle + 0xC) = 0;
        particle[8] = random_next_int();
        particle[2] = *random_velocity_particle_textures[0];
        x = rand_range(-1.0f, 1.0f);
        y = rand_range(-1.0f, 1.0f);
        z = rand_range(-1.0f, 1.0f);
        offset = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
        offset = vu0_resize_at(&offset, length);
        vars->velocity = vu0_add_xyz(*velocity, offset);
        vars->velocity = vu0_set_w(vars->velocity, vu0_w_float(length * 0.75f));
        *(s16 *)(particle + 0xA) = life;
        vars->b1B = life;
        vars->b18 = b18;
        vars->size_start = size;
        vars->rgba_start = rgba;
        vars->rgba_end = rgba_end;
        vars->b1A = b1A;
        vars->b19 = b19;
    }
    return particle;
}
