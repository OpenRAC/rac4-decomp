/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern f32 hero_motion_rate_scale;
extern f32 seconds_per_frame;
extern f32 math_atan2(f32, f32);
extern f32 game_spring(f32 *, f32 *, f32, f32, f32, f32);

/* Returns the length of a vector's x, y and z. */
static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(v), vu0_ones()), saved));
}

/* Returns the distance between two points in x and y. */
static __inline__ f32 distance_xy(vu0_q *a, vu0_q *b) {
    vu0_q saved[2];
    vu0_q to = *b;

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(*a, to))), saved));
}

/* Whether the hero is nearly still in the air against something, in a state that can be pushed away. */
static __inline__ s32 touches_point(u8 *hero) {
    s32 touching = 0;

    if (hero[0x226] != 0) {
        if (0.0f < *(f32 *)(hero + 0x2CC) && *(f32 *)(hero + 0x1B0) < seconds_per_frame * 3.0f * *(f32 *)(hero + 0x25C4)) {
            if (length_xyz(*(vu0_q *)(hero + 0x130)) < seconds_per_frame * 3.0f * *(f32 *)(hero + 0x25C4)) {
                if (*(f32 *)(hero + 0x2E08) < 0.2f) {
                    s32 mode = *(s32 *)(hero + 0x25D4);

                    if (mode == 0 || mode == 2 || mode == 4 || mode == 10 || mode == 1) {
                        touching = 1;
                    }
                }
            }
        }
    }
    return touching;
}

/* Pushes the hero away from the point he touched while nearly still, until he is 0.9 of his radius clear of it. */
void hero_push_off_contact(u8 *hero) {
    if ((u8)touches_point(hero)) {
        *(s16 *)(hero + 0x3CC) = 5;
    }
    if (*(s16 *)(hero + 0x3CC) != 0) {
        f32 distance;
        f32 clearance;
        f32 yaw;
        f32 overlap;
        s32 vf15;

        distance = distance_xy((vu0_q *)(hero + 0xA0), (vu0_q *)(hero + 0x1E0));
        clearance = *(f32 *)(hero + 0x204) * 0.9f;
        if (distance < clearance) {
            vu0_q pos = *(vu0_q *)(hero + 0xA0);
            vu0_q point = *(vu0_q *)(hero + 0x1E0);
            f32 pair[2];

            yaw = math_atan2(vec_x(pos) - vec_x(point), vec_y(pos) - vec_y(point));
            if (distance < *(f32 *)(hero + 0x204) * 0.05f) {
                yaw = *(f32 *)(hero + 0xB8);
            }
            overlap = distance - clearance;
            {
                f32 size = *(f32 *)(hero + 0x25C4);

                game_spring(&overlap, (f32 *)(hero + 0x214), 0.0f, hero_motion_rate_scale * 0.03f * size,
                              hero_motion_rate_scale * 0.3f * size, seconds_per_frame * 2.8f * size);
            }
            vu0_sin_cos(yaw, pair, vf15);
            *(vu0_q *)(hero + 0x140) = vu0_set_xyz(*(vu0_q *)(hero + 0x140),
                vu0_pack(vu0_pair_floats(pair[1] * *(f32 *)(hero + 0x214), pair[0] * *(f32 *)(hero + 0x214)),
                         vu0_pair_const(0, 0)));
        }
    } else {
        *(f32 *)(hero + 0x214) = 0.0f;
    }
}
