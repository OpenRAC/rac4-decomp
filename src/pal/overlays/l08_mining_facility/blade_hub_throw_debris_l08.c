/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xF0 - 0x20];
    vu0_q colour;
} Moby;

extern void moby_part_bounding_sphere(Moby *, s32, vu0_q *);
extern f32 rand_range_pal(f32, f32);
extern s32 moby_spawn_debris(Moby *, s32, s32, s32, vu0_q, vu0_q *, vu0_q, s32, f32, f32, s32, s32, s32, s32);

/* Spawns one piece with its own copy of the colour. */
static __inline__ void spawn_piece(Moby *moby, s32 i, vu0_q position, const vu0_q *source, vu0_q direction, f32 size, f32 speed) {
    vu0_q colour[1];
    colour[0] = *source;
    moby_spawn_debris(moby, 2, 0x20E5, i, position, colour, direction, 0xFF, size, speed, 0xF0, 1, 0x80, 0);
}

/* Throws the given number of debris pieces off a moby, seven sources at a time. */
void blade_hub_throw_debris_l08(Moby *moby, vu0_q *push, vu0_q *aim, s32 count) {
    s32 i;

    while (count > 0) {
        for (i = 0; i < 7 && count > 0; i++) {
            vu0_q position;
            vu0_q direction;
            f32 speed;
            f32 size;

            moby_part_bounding_sphere(moby, i, &position);
            position = vu0_sub_xyz(moby->position, position);
            position = vu0_add_xyz(position, *push);
            direction = *aim;
            direction = vu0_add_x(direction, vu0_float_x(rand_range_pal(-0.1f, 0.1f)));
            direction = vu0_add_y(direction, vu0_float_x(rand_range_pal(-0.1f, 0.1f)));
            direction = vu0_add_z(direction, vu0_float_x(rand_range_pal(-0.1f, 0.1f)));
            direction = vu0_resize_at(&direction, rand_range_pal(4.0f, 7.0f) * (0.020000001f));
            count--;
            size = rand_range_pal(90.0f, 270.0f);
            speed = rand_range_pal(10.0f, 20.0f);
            spawn_piece(moby, i, position, &moby->colour, direction, size, speed);
        }
    }
}
