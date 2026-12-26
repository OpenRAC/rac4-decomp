/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Target;

typedef struct {
    u8 pad000[0x1A0];
    u8 *sprites;
} SpriteTable;

extern SpriteTable particle_texture_lists;
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern u8 *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void up_vector_at(vu0_q *, vu0_q *, s32);

/* Throws sparks upwards from around the target, four for each unit of size; heat makes them faster and spreads them. One
 * in five is dark, and wider. */
void sparks_spray_from_target(Target *target, f32 heat, f32 size) {
    vu0_q centre;
    vu0_q up;
    f32 spread;
    s32 count, i;

    centre = target->position;
    up_vector_at(&centre, &up, 0);
    spread = size * (heat * 0.20000002f + 0.1f);
    count = size * 4.0f;
    for (i = 0; i < count; i++) {
        vu0_q place;
        vu0_q speed;
        s32 life, color, dark;
        f32 pace, wide, grow;
        u8 *particle;

        vector_random_speed_pal(&place, 0.0f, spread);
        place = vu0_add_xyz(place, centre);
        pace = rand_range_pal(0.1f, heat * 3.5f + 1.5f) * 0.020000001f;
        speed = vu0_scale_xyz(up, vu0_float_x(pace));
        dark = rand_below_pal(5) == 0;
        if (dark) {
            life = rand_int_pal(10, 15);
            color = 0x7F000000;
            wide = size * heat * 0.20000002f + 0.4f;
            grow = size * 0.5f;
        } else {
            life = rand_int_pal(10, 15);
            color = 0x7F804020;
            wide = size * heat * 0.4f + 0.4f;
            grow = size * 0.3f;
        }
        particle = particle_spawn_size_color_blend(&place, &speed, (life * 5 + 2) / 6, rand_int_pal(-1, 2), color, 0x804020, 0,
                                 wide * 210000.0f, grow * 210000.0f, rand_range_pal(-1.5f, -1.0f));
        if (particle != 0) {
            particle[9] = 0x22;
            particle[2] = particle_texture_lists.sprites[rand_below_pal(4)];
            if (dark) {
                particle[3] = 0x44;
            } else {
                particle[3] = rand_below_pal(3) ? 0x48 : 0x44;
            }
        }
    }
}
