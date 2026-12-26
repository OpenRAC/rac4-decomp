/* cflags: -mvu0-use-vf0-vf6 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x20];
    s32 sound;
} Comet;

typedef struct {
    u8 pad0[0xAC];
    Comet *comet;
} Moby;

extern s32 comet_sparks_per_update;
extern f32 D_00222C8C__pal;
extern s32 D_00223AD0;
extern vu0_q camera_position;
extern s32 rand_below_pal(s32);
extern void comet_spawn_dirt(vu0_q *);
extern void comet_spawn_debris(Moby *);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern u8 *particle_spawn_spinning_flyer(vu0_q *, vu0_q *, s32, s32, f32, f32, s32, s32, s32, s32, s32);
extern void comet_spawn_sparks(vu0_q *);

/* A vector resized to a length. */
static __inline__ vu0_q resized(const vu0_q *v, f32 length) {
    return vu0_resize_own(*v, length);
}

/* Adds a vector onto a point. */
static __inline__ void add_to(vu0_q *a, vu0_q b) {
    *a = vu0_add_xyz(*a, b);
}

/* Moves a point some way toward another. */
static __inline__ vu0_q moved(const vu0_q *from, vu0_q to, f32 length) {
    vu0_q position = *from;
    vu0_q way = vu0_sub_xyz(to, position);

    add_to(&position, resized(&way, length));
    return position;
}

/* Updates a comet: moves along as many times as the frame rate asks, then throws a spark from a point
 * toward the camera. spot is read before it is set, as on the disc: only its w is left. */
void comet_update(Moby *moby) {
    Comet *comet = moby->comet;
    s32 count = comet_sparks_per_update;
    vu0_q spot, velocity, position;
    f32 elevation, heading, size;
    f32 x, y, z;
    s32 i;

    if (D_00222C8C__pal > 0.7f && D_00222C8C__pal < 0.85f) {
        count--;
    } else if (D_00222C8C__pal > 0.85f) {
        count -= 2;
    }
    for (i = 0; i < count; i++) {
        if (rand_below_pal(4)) {
            comet_spawn_dirt(&comet->position);
        } else if (comet->sound >= 0) {
            comet_spawn_debris(moby);
            comet->sound = -1;
        }
    }
    elevation = rand_range_pal(-0.9599311f, -1.3962634f);
    heading = rand_angle_pal();
    velocity = vector_from_angles_pal(&D_00223AD0, rand_range_pal(0.0f, 0.5f) * 0.020000001f, heading, elevation);
    position = moved(&comet->position, camera_position, 0.15f);
    x = vec_x(position);
    size = rand_range_pal(30000.0f, 60000.0f);
    x += rand_range_signed_pal(0.0f, 0.15f);
    spot = vu0_set_x(spot, vu0_float_x(x));
    y = vec_y(position) + rand_range_signed_pal(0.0f, 0.15f);
    spot = vu0_set_y(spot, vu0_float_x(y));
    z = vec_z(position) + rand_range_signed_pal(0.0f, 0.15f);
    spot = vu0_set_z(spot, vu0_float_x(z));
    particle_spawn_spinning_flyer(&spot, &velocity, 0x4F93E5FF, 0x102434EE, size, 0.0f, rand_int_pal(8, 17), 1, -1, -1, 1);
    comet_spawn_sparks(&comet->position);
}
