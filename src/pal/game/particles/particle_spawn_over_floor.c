#include "pal/player_slots.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *over_floor_particle_textures[];
extern s32 is_online_game;

extern u8 *particle_alloc(s32);
extern f32 rand_range_pal(f32, f32);
extern s16 rand_int_pal(s32, s32);
extern f32 water_surface_height(u128, s32);
extern f32 rand_angle_pal(void);

// Takes a particle of type 0x22 from `particle_alloc` and fills it like `particle_spawn_gray_speck`: arg2, colour
// bytes 0x44, a random size (0.75..1.25 * scale), 5250 at +0xC, a random byte around -0x80, the byte
// `over_floor_particle_textures`[0] points to, and a random value 0x3A..0x75. Its height is the given one, or (when it is
// -1) taken from `water_surface_height` or from the 10 entries of `hero_list`; then random spin and rates, vel
// and pos.
u8 *particle_spawn_over_floor(u128 *pos, f32 *vel, s32 arg2, f32 scale, f32 height) {
    u8 *p = particle_alloc(0x22);
    f32 *vars;
    s32 i;
    u8 *pl;

    if (p != NULL) {
        *(s32 *)(p + 4) = arg2;
        p[1] = 0;
        vars = (f32 *)(p + 0x20);
        p[9] = 0x44;
        p[3] = 0x44;
        vars[3] = rand_range_pal(0.75f, 1.25f) * scale;
        *(f32 *)(p + 0xC) = 5250.0f;
        p[8] = rand_int_pal(-10, 10) - 0x80;
        p[2] = *over_floor_particle_textures[0];
        *(s16 *)(p + 0xA) = rand_int_pal(0x3A, 0x75);
        if (height == -1.0f) {
            if (is_online_game == 0) {
                for (i = 0, pl = hero_list[0]; i < PAL_PLAYER_SLOT_COUNT; pl = hero_list[++i]) {
                    if (pl != NULL) {
                        if (*(s32 *)(pl + 0x25CC) == 0x30) {
                            vars[4] = *(f32 *)(pl + 0xA8) + 0.4f;
                        } else {
                            vars[4] = *(f32 *)(pl + 0x2E0);
                        }
                    }
                }
            } else {
                vars[4] = water_surface_height(*pos, 0);
            }
        } else {
            vars[4] = height;
        }
        vars[5] = rand_angle_pal();
        vars[6] = rand_range_pal(0.03490659f, 0.13962635f);
        vars[7] = rand_range_pal(0.010000001f, 0.028f);
        vars[0] = vel[0];
        vars[1] = vel[1];
        vars[2] = vel[2];
        *(u128 *)(p + 0x10) = *pos;
    }
    return p;
}
