/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0xC0];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad00[0xD4];
    u8 *sprite;
} SpriteTable;

extern SpriteTable particle_texture_table;
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern u8 *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32);

/* The two colors of a spark. */
s32 tether_beam_spark_colors[2] = {0x80805040, 0x40007EFF};

/* The second row of a moby's basis. */
static __inline__ vu0_q second_row(const vu0_q *basis) {
    return basis[1];
}

/* Throws one spark from a random place near centre, against the second row of the moby's basis. */
void tether_beam_throw_spark(Moby *moby, vu0_q centre) {
    vu0_q place;
    vu0_q speed;
    s32 i;

    for (i = 0; i < 1; i++) {
        vu0_q way;
        u8 *particle;

        vector_random_speed(&place, 0.0f, 0.2f);
        place = vu0_add_xyz(place, centre);
        vector_random_speed(&speed, 0.0f, 0.5f);
        way = vu0_add_xyz(speed, second_row(moby->basis));
        speed = vu0_scale_xyz(vu0_scale_xyz(way, vu0_const_x(0xBF800000)),
                              vu0_float_x(rand_range(2.4f, 15.0f) * 0.016666668f));
        particle = particle_spawn_size_color_blend(&place, &speed, rand_int(7, 17), rand_int(-2, 2),
                                 rand_below(3) ? tether_beam_spark_colors[0] : 0x7F002FFF, tether_beam_spark_colors[rand_below(2)], 0,
                                 rand_range(0.1875f, 0.3125f) * 210000.0f, 0.1f, 15.0f);
        if (particle != 0) {
            particle[2] = particle_texture_table.sprite[0];
        }
    }
}
