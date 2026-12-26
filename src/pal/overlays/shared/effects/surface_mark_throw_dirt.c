/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 current_level[2];
extern u8 *particle_texture_table[];
extern void vector_random_in_shell(vu0_q *, f32, f32);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Throws 20 to 30 small bits of dirt up from a point, in a colour that depends on the level. */
void surface_mark_throw_dirt(vu0_q position)
{
    s32 count = rand_int_pal(20, 30);
    s32 i;

    for (i = 0; i < count; i++) {
        vu0_q velocity;
        f32 fall = 15.6f;
        f32 rise;
        f32 size;
        s32 color;
        u8 *particle;

        vector_random_in_shell(&velocity, 0.040000003f, 0.24000001f);
        rise = rand_range_pal(5.0f, 11.0f) * 0.020000001f;
        velocity = vu0_set_zf(velocity, rise);
        size = rand_range_pal(0.08f, 0.25f);
        rand_below_pal(3);
        switch (current_level[0]) {
        case 6:
        case 0x1A:
        case 0x2E:
            color = rand_below_pal(3) != 0 ? 0x605129 : 0x5A523E;
            break;
        default:
            color = rand_below_pal(3) != 0 ? 0x263438 : 0x273538;
            break;
        }
        particle = func_L00_0061AB40(&position, &velocity, (rand_int_pal(70, 120) * 5 + 2) / 6, color, -2, 0x7F, 0,
                                     size * 210000.0f, size * 210000.0f, fall * 0.00040000002f, 0);
        if (particle != 0) {
            particle[2] = particle_texture_table[0x61][rand_below_pal(3) + 10];
            particle[3] = 0x44;
        }
    }
}
