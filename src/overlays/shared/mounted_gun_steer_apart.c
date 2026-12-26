/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x160];
    vu0_q velocity;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20;
    u8 group;
    u8 pad22[0xAC - 0x22];
    Vars *vars;
    u8 padB0[0x100 - 0xB0];
} Moby;

extern Moby *moby_array;
extern s32 moby_group_last_index;
extern s16 *moby_group_lists[];

static __inline__ f32 left(f32 a, f32 b) {
    return 2.0f - a / b;
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xy(vu0_square(v));

    return vu0_read_x(vu0_sqrt(sum, saved));
}

static __inline__ f32 length2_xy(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_xy(vu0_mul(v, v));

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), &saved[0]);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Turns an object's velocity away from the others of its group that it is heading for, keeping its speed. */
void mounted_gun_steer_apart(Moby *moby) {
    Vars *vars = moby->vars;
    f32 speed = length_xy(vars->velocity);
    s16 *member = moby_group_lists[moby->group];
    vu0_q separation = vu0_zero();

    for (; moby->group != 0xFF && moby_group_last_index >= moby->group && member != 0 &&
           (member[-1] >= 0 || member == moby_group_lists[moby->group]); member++) {
        Moby *other = &moby_array[*member & 0x7FFF];
        vu0_q to;
        f32 distance;

        if (other == 0) {
            break;
        }
        if (other != moby) {
            vu0_q *dir = &to;

            to = vu0_sub_xyz(other->position, moby->position);
            to = vu0_set_z(to, vu0_const_x(0));
            distance = length2_xy(to);
            if (distance < 324.0f) {
                vu0_unit_xy(dir);
                if (dot(to, vars->velocity) > 0.5f) {
                    f32 size = left(distance, 162.0f);

                    size = size < 1.0f ? size : 1.0f;
                    size = size > 0.0f ? size : 0.0f;
                    separation = vu0_sub_xyz(separation, vu0_resize_copy(to, size * 0.5f));
                }
            }
        }
    }
    vars->velocity = vu0_resize_copy_xy(vu0_add_xyz(vars->velocity, separation), speed);
}
