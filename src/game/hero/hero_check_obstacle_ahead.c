/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x204];
    f32 radius;
    u8 pad208[0x2F90 - 0x208];
    f32 obstacle_probe_height;
    f32 obstacle_probe_reach;
    f32 obstacle_distance;
} Hero;

extern void object_offset_point_polar(Hero *, vu0_q *, f32, f32, f32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern vu0_q coll_hit_point[];

static __inline__ vu0_q distance(vu0_q a, const vu0_q *b, vu0_q *saved) {
    vu0_q product = vu0_square(vu0_sub_xyz(a, *b));
    vu0_q root = vu0_length_x(saved, vu0_sum_slot_xyz(product, vu0_ones(), saved), product);

    saved[1] = root;
    return root;
}

/* Tests a line forward at a height, keeping the last distance; 1 if something is within reach. */
s32 hero_check_obstacle_ahead(Hero *hero, f32 *out_distance, f32 height, f32 reach) {
    vu0_q saved[2];

    if (fabs_asm(height - hero->obstacle_probe_height) > 0.133f || reach > hero->obstacle_probe_reach) {
        f32 zero = 0.0f;
        f32 length = reach + 1.0f;
        vu0_q start[1];
        vu0_q end[1];

        hero->obstacle_probe_height = height;
        hero->obstacle_probe_reach = length;
        object_offset_point_polar(hero, start, hero->radius - 0.02f, zero, height, 1);
        object_offset_point_polar(hero, end, length, zero, height, 1);
        if (coll_test_line(start, end, 2, 0, 0)) {
            vu0_store_x(&hero->obstacle_distance, distance(start[0], coll_hit_point, saved));
        } else {
            hero->obstacle_distance = 2000.0f;
        }
    }
    if (hero->obstacle_distance < reach) {
        if (out_distance != 0) {
            *out_distance = hero->obstacle_distance;
        }
        return 1;
    }
    return 0;
}
