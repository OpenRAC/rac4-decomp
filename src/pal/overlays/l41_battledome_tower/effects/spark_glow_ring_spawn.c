/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x11];
    s16 range;
} Moby;

typedef struct {
    vu0_q position;
    u8 pad10[0x460];
} Camera;

extern s32 current_view;
extern s32 is_multiplayer;
extern u8 D_00222618[4];
extern Camera view_cameras[];
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern void moby_get_ring_spark_position(Moby *, vu0_q *, s32);
extern s32 point_is_in_camera_view(vu0_q *, f32);
extern void spark_glow_particle_spawn(Moby *, vu0_q *, s32, s32);
extern void moby_update_glow_slot(Moby *, vu0_q *, s32);
extern void spark_glow_ring_draw_callback(void *);

/* The distance between two points, level. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* One number over another. */
static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* A number of frames, given in 60ths of a second, as PAL frames. */
static __inline__ f32 frames(f32 n, f32 full) {
    return (n * 5.0f + 2.0f) / full;
}

/* Makes the eight sparks of a ring while a view is near enough, with longer lives close to the camera. */
s32 spark_glow_ring_spawn(Moby *moby, u8 *rider) {
    vu0_q place;
    vu0_q *center = &moby->position;
    s32 i, life;
    f32 part;

    if (rider != 0) {
        center = (vu0_q *)(rider + 0xA0);
    }
    if (point_is_in_camera_view(center, is_multiplayer == 1 ? moby->range : 48.0f) == 0) {
        return 0;
    }
    if (moby->state != 3) {
        callback_list_append_pal(D_00222618, spark_glow_ring_draw_callback, moby);
    }
    part = 1.0f - ratio(distance(moby->position, view_cameras[current_view].position) - 10.0f, 10.0f);
    part = part < 1.0f ? part : 1.0f;
    part = part > 0.0f ? part : 0.0f;
    life = frames(part * 20.0f + 5.0f, 6.0f);
    for (i = 0; i < 8; i++) {
        moby_get_ring_spark_position(moby, &place, i);
        spark_glow_particle_spawn(moby, &place, life, i);
        moby_update_glow_slot(moby, &place, i);
    }
    return 0;
}
