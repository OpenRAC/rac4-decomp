/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

s32 eruption_spark_rare_color = 0x273538;
s32 eruption_spark_common_color = 0x263438;
extern s32 current_level;
extern u8 *particle_texture_lists[];
extern void vector_random_in_shell(void *, f32, f32);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern u8 *particle_spawn_falling_puff_pal(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Spawns two sprites flying upward from a point, coloured per level. */
void eruption_sparks_spawn(u8 *moby, void *position) {
    vu0_q velocity;
    s32 i;
    s32 color;
    f32 size, rotation;
    u8 *particle;
    u8 *vars = *(u8 **)(moby + 0xAC);

    for (i = 1; i >= 0; i--) {
        vector_random_in_shell(&velocity, 0.020000001f, 0.050000004f);
        if (vars[0xBE] == 0) {
            f32 z = fabs_asm(vu0_lane_z(velocity)) + rand_range_pal(*(f32 *)(vars + 0xA4) * 3.5f, *(f32 *)(vars + 0xA4) * 5.25f) * 0.020000001f;

            velocity = vu0_set_z(velocity, vu0_float_x(z));
        } else {
            f32 speed = rand_range_pal(*(f32 *)(vars + 0xA4) * 3.5f, *(f32 *)(vars + 0xA4) * 5.25f) * 0.020000001f;

            velocity = vu0_add_xyz(vu0_scale_xyz(*(vu0_q *)vars, vu0_float_x(speed)), velocity);
        }
        rotation = 15.6f;
        size = rand_range_pal(0.06f, 0.22f);
        color = rand_below_pal(3) ? eruption_spark_common_color : eruption_spark_rare_color;
        switch (current_level) {
        case 32:
            color = rand_below_pal(3) ? 0x364E4E : 0x688383;
            rotation = *(f32 *)(vars + 0xA8);
            break;
        case 41:
            color = rand_below_pal(3) ? 0x605129 : 0x5A523E;
            break;
        case 42:
            color = rand_below_pal(3) ? 0x263438 : 0x273538;
            break;
        }
        particle = particle_spawn_falling_puff_pal(position, &velocity, (rand_int_pal(90, 150) * 5 + 2) / 6, color, -2, 127, 127, size * 210000.0f, size * 210000.0f, rotation * 0.00040000002f, 0);
        if (particle) {
            particle[2] = particle_texture_lists[0x61][rand_below_pal(3) + 10];
            particle[3] = 68;
        }
    }
}
