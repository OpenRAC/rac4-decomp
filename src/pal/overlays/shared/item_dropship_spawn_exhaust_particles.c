/* cflags: -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xC0 - 0x20];
    vu0_q rows[3];
} Moby;

typedef struct {
    f32 heights[8];
} ExhaustHeights;

extern s32 game_frame_count;
extern s32 current_level;
extern ExhaustHeights D_003B37C0;

extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* The quadword of two pairs of floats. */
static __inline__ vu0_q four(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* Sets a direction. */
static __inline__ void set(vu0_q *v, vu0_q xy, vu0_q zw) {
    *v = vu0_join(xy, zw);
}

/* Moves a point. */
static __inline__ void move(vu0_q *v, vu0_q by) {
    *v = vu0_add_xyz(*v, by);
}

/* A random step to a side, of at most the given length. */
static __inline__ vu0_q sideways(f32 most) {
    return four(vu0_xy_mixed(0.0f, rand_range_pal(-most, most)), vu0_z_const(0));
}

/* Puts particles along the object's two sides and at its rear, fewer of them in the two larger levels. */
void item_dropship_spawn_exhaust_particles(Moby *moby) {
    f32 side = 2.9f;
    f32 height0 = -5.63f;
    f32 height1 = -6.76f;
    ExhaustHeights heights = D_003B37C0;
    vu0_q way;
    vu0_q point;
    vu0_q rear;
    vu0_q rear_way;
    s32 count;
    s32 step;
    s32 i;
    s32 j;

    if (current_level == 1 || current_level == 0x15) {
        count = 0x20;
        step = 1;
    } else {
        count = 8;
        step = 10;
    }
    for (i = 0; i < count; i++) {
        if (step == 1) {
            f32 x = !(i & 1) ? -side : side;
            f32 h = heights.heights[i / 4];
            vu0_q from = four(vu0_xy_mixed(x, h), vu0_z_float_q(height0));
            vu0_q to = four(vu0_xy_mixed(0.0f, h), vu0_z_float_q(height1));
            point = vu0_add_xyz(vector_lerp(from, to, rand_range_pal(0.0f, 1.0f)), sideways(0.4f));
        } else {
            f32 x = !(game_frame_count & 1) ? -side : side;
            f32 h = heights.heights[i];
            vu0_q from = four(vu0_xy_mixed(x, h), vu0_z_float_q(height0));
            vu0_q to = four(vu0_xy_mixed(0.0f, h), vu0_z_float_q(height1));
            point = vu0_add_xyz(vector_lerp(from, to, rand_range_pal(0.0f, 1.0f)), sideways(0.4f));
        }
        set(&way, vu0_xy_const(0, 0), vu0_z_const(0xBDF5C290));
        point = vu0_turn(point, moby->rows);
        point = vu0_add_xyz(point, moby->pos);
        if (step == 1) {
            func_L00_0061AB40(&point, &way, rand_int_pal(10, 25), 0x804080FF, 0x23, 0x40, 0, 0xE, 147000.0f, 10500.0f, 0.0f);
        } else {
            func_L00_0061AB40(&point, &way, rand_int_pal(10, 15), 0x804080FF, 0x23, 0x80, 0x30, 0xE, 357000.0f, 210000.0f, 0.0f);
        }
    }
    for (j = 0; j < 25 / step; j++) {
        f32 x;
        f32 y;
        f32 z;

        rear = j % 2 == 0 ? four(vu0_xy_const(0x3FC00000, 0xC1BA6666), vu0_z_const(0x3F000000)) : four(vu0_xy_const(0xBFC00000, 0xC1BA6666), vu0_z_const(0x3F000000));
        x = rand_range_pal(-1.4f, 1.4f);
        y = rand_range_pal(-1.4f, 1.4f);
        z = rand_range_pal(-1.8f, 1.8f);
        move(&rear, four(vu0_quad_xy(x, y), vu0_z_float_q(z)));
        rear = vu0_turn(rear, moby->rows);
        rear = vu0_add_xyz(rear, moby->pos);
        set(&rear_way, vu0_xy_const(0, 0xBDF5C290), vu0_z_const_low(0));
        rear_way = vu0_turn(rear_way, moby->rows);
        if (step == 1) {
            func_L00_0061AB40(&rear, &rear_way, rand_int_pal(15, 40), 0x804080FF, 0x23, 0x40, 0, 0xE, 147000.0f, 10500.0f, 0.0f);
        } else {
            func_L00_0061AB40(&rear, &rear_way, rand_int_pal(10, 20), 0x804080FF, 0x23, 0x80, 0x30, 0xE, 357000.0f, 210000.0f, 0.0f);
        }
    }
}
