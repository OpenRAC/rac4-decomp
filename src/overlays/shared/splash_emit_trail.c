/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *D_002989B4[];
extern u8 *splash_trail_particle_texture[];
extern u8 *D_00298AFC[];

extern void vector_random_speed(vu0_q *, f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern u8 *particle_type_61_spawn(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void up_vector_at(void *, vu0_q *, s32);
extern f32 rand_range(f32, f32);
extern void particle_spawn_falling_drop(void *, void *, u32, f32, f32);

/* Emits the blob's trail for one frame: a sprite particle drifting off it, or a falling spark. */
void splash_emit_trail(u8 *moby, s32 arg1, s32 type) {
    vu0_q velocity, position, normal;
    u8 *particle;

    switch (type) {
    case 0:
        vector_random_speed(&velocity, 0.035f, 0.05f);
        position = vu0_add_xyz(vu0_scale_lit(velocity, 10.0f), *(vu0_q *)(moby + 0x10));
        particle = particle_type_61_spawn(&position, &velocity, rand_int(10, 30), 0x5A182, rand_int(-1, -3), 0x30, 0, 0,
                                     94500.0f, 199500.0f, 0.006666667f);
        if (particle) {
            particle[3] = rand_below(2) ? 0x48 : 0x44;
            particle[2] = *D_002989B4[0];
        }
        break;
    case 1:
        vector_random_speed(&velocity, 0.01f, 0.04f);
        position = vu0_add_xyz(vu0_scale_lit(velocity, 10.0f), *(vu0_q *)(moby + 0x10));
        particle = particle_type_61_spawn(&position, &velocity, rand_int(10, 30), 0x5A182, rand_int(-1, -3), 0x20, 0, 0,
                                     73500.0f, 52500.0f, 0.006666667f);
        if (particle) {
            particle[3] = rand_below(2) ? 0x48 : 0x44;
            particle[2] = *D_00298AFC[0];
        }
        break;
    case 2:
        vector_random_speed(&velocity, 0.01f, 0.03f);
        position = vu0_add_xyz(vu0_scale_lit(velocity, 10.0f), *(vu0_q *)(moby + 0x10));
        particle = particle_type_61_spawn(&position, &velocity, rand_int(10, 30), 0x5A182, rand_int(-1, -3), 0x20, 0, 0,
                                     73500.0f, 31500.001953125f, 0.006666667f);
        if (particle) {
            particle[3] = rand_below(2) ? 0x48 : 0x44;
            particle[2] = *splash_trail_particle_texture[0];
        }
        break;
    case 3:
        if (arg1 == 0) {
            if (rand_below(2) == 0) {
                vector_random_speed(&velocity, 0.01f, 0.03f);
                position = vu0_add_xyz(vu0_scale_lit(velocity, 20.0f), *(vu0_q *)(moby + 0x10));
                up_vector_at(moby + 0x10, &normal, 0);
                normal = vu0_resize_at(&normal, -rand_range(0.01f, 0.05f));
                particle_spawn_falling_drop(&position, &normal, 0x4005A182, -1.0f, -0.0027777778f);
            }
        }
        break;
    }
}
