/* cflags: -O2 -G8 -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern u8 *D_00298B50[];

extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void vector_random_in_shell(vu0_q *, f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern u8 *particle_spawn_flat_ring(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern u8 *particle_spawn_attached_sprite(vu0_q *, s32, u8, s32, s32, s32, s32, s32, f32);
extern void particle_spawn_type_3c(vu0_q, vu0_q, s32, s32, u8, s32, s32, s32, f32);

/* Spawns the object's sparkle and glow, and on odd frames a drifting speck while the object is in state 0 or 3. */
void pickup_spawn_sparkles(u8 *moby) {
    vu0_q spot;
    u8 *glow;
    s32 life;
    s32 colour;
    vu0_q at;
    vu0_q none;

    if (rand_below_pal(0x7D) == 0) {
        particle_spawn_flat_ring((vu0_q *)(moby + 0x10), 0x1E, 2.0f, 0.5f, 0x60204080, 0x10, rand_below_pal(1) ? -4 : 4, 0, 0.0f, 0);
    }
    glow = particle_spawn_attached_sprite((vu0_q *)(moby + 0x10), 0x90204080, 0, 0, 0, 2, 0, 0, 0.6f);
    if (glow != 0) {
        glow[2] = *D_00298B50[0];
    }
    if (game_frame_count & 1) {
        if (moby[0x20] == 0 || moby[0x20] == 3) {
            vector_random_in_shell(&spot, 0.0f, 0.05f);
            spot = vu0_add_xyz(spot, *(vu0_q *)(moby + 0x10));
            life = rand_int_pal(0x21, 0x4b);
            colour = color_mix_pal(0x60004040, 0x60202040, rand_range_pal(0.0f, 1.0f));
            at = *(vu0_q *)(moby + 0x10);
            none = vu0_zero_held();
            particle_spawn_type_3c(at, none, colour, life, rand_below_pal(0x100), 0, 0x40, 0, 0.125f);
        }
    }
}
