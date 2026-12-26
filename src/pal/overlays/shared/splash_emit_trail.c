/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern u8 *D_00270A74[];
extern u8 *splash_trail_particle_texture[];
extern u8 *D_L01_00298BFC[];

extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern s32 rand_int_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern u8 *func_L00_0061AB40(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void up_vector_at(void *, vu0_q *, s32);
extern f32 rand_range_pal(f32, f32);
extern void particle_spawn_falling_drop(void *, void *, u32, f32, f32);

/* Emits the blob's trail for one frame: a sprite particle drifting off it, or a falling spark. */
void splash_emit_trail(u8 *moby, s32 arg1, s32 type) {
    vu0_q velocity, position, normal;
    u8 *particle;

    switch (type) {
    case 0:
        vector_random_speed_pal(&velocity, 0.035f, 0.05f);
        position = vu0_add_xyz(vu0_scale_lit(velocity, 10.0f), *(vu0_q *)(moby + 0x10));
        particle = func_L00_0061AB40(&position, &velocity, (rand_int_pal(10, 30) * 5 + 2) / 6, 0x5A182, rand_int_pal(-1, -3), 0x30, 0, 0,
                                     94500.0f, 199500.0f, 0.0096f);
        if (particle) {
            particle[3] = rand_below_pal(2) ? 0x48 : 0x44;
            particle[2] = *D_00270A74[0];
        }
        break;
    case 1:
        vector_random_speed_pal(&velocity, 0.01f, 0.04f);
        position = vu0_add_xyz(vu0_scale_lit(velocity, 10.0f), *(vu0_q *)(moby + 0x10));
        particle = func_L00_0061AB40(&position, &velocity, (rand_int_pal(10, 30) * 5 + 2) / 6, 0x5A182, rand_int_pal(-1, -3), 0x20, 0, 0,
                                     73500.0f, 52500.0f, 0.0096f);
        if (particle) {
            particle[3] = rand_below_pal(2) ? 0x48 : 0x44;
            particle[2] = *D_L01_00298BFC[0];
        }
        break;
    case 2:
        vector_random_speed_pal(&velocity, 0.01f, 0.03f);
        position = vu0_add_xyz(vu0_scale_lit(velocity, 10.0f), *(vu0_q *)(moby + 0x10));
        particle = func_L00_0061AB40(&position, &velocity, (rand_int_pal(10, 30) * 5 + 2) / 6, 0x5A182, rand_int_pal(-1, -3), 0x20, 0, 0,
                                     73500.0f, 31500.001953125f, 0.0096f);
        if (particle) {
            particle[3] = rand_below_pal(2) ? 0x48 : 0x44;
            particle[2] = *splash_trail_particle_texture[0];
        }
        break;
    case 3:
        if (arg1 == 0) {
            if (rand_below_pal(2) == 0) {
                vector_random_speed_pal(&velocity, 0.01f, 0.03f);
                position = vu0_add_xyz(vu0_scale_lit(velocity, 20.0f), *(vu0_q *)(moby + 0x10));
                up_vector_at(moby + 0x10, &normal, 0);
                normal = vu0_resize_at(&normal, -rand_range_pal(0.01f, 0.05f));
                particle_spawn_falling_drop(&position, &normal, 0x4005A182, -1.0f, -0.004f);
            }
        }
        break;
    }
}
