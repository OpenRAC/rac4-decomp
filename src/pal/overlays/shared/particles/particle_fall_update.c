/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef union Grav {
    vu0_q q;
    f32 f[4];
} Grav;

extern s32 current_level;
extern s32 particle_wind[2];
extern f32 particle_fall_min_floor_height;
extern void particle_free(void *);
extern f32 height_map_lookup(vu0_q);

static inline s32 outside(vu0_q p, f32 floor) {
    return vec_z(p) < floor || vec_x(p) < 0.0f || vec_y(p) < 0.0f || vec_x(p) > 1024.0f || vec_y(p) > 1024.0f;
}

static inline s32 below(f32 a, f32 b) {
    return a < b;
}

static inline s32 changed(s32 x, s32 at_x, s32 y, vu0_q p) {
    return x != at_x || y != (s32)vec_y(p);
}

/* Move a falling particle by its velocity and gravity; free it below its floor or off the map. */
void particle_fall_update(u8 *particle) {
    f32 floor_z = vu0_lane_w(*(vu0_q *)(particle + 0x30));
    vu0_q *velocity = (vu0_q *)(particle + 0x30);
    vu0_q step, old, next;
    Grav *gravity;
    s32 x, y;
    f32 ground_z;

    if (current_level == 0xF) {
        if (!(u8)below(*(f32 *)(particle + 0x18), floor_z)) goto body;
        goto remove;
    } else if ((u8)outside(*(vu0_q *)(particle + 0x10), floor_z)) {
        goto remove;
    }
body:
    step = vu0_add_xyz(*velocity, *(vu0_q *)particle_wind);
    gravity = (Grav *)particle_wind;
    old = *(vu0_q *)(particle + 0x20);
    x = (s32)vec_x(old);
    y = (s32)vec_y(old);
    next = vu0_add_xyz(old, step);
    *(vu0_q *)(particle + 0x20) = next;
    *(vu0_q *)(particle + 0x10) = vu0_add_xyz(*(vu0_q *)(particle + 0x10), step);
    if (*(s16 *)(particle + 0xA) != 2) {
        s32 at_x = (s32)vec_x(*(vu0_q *)(particle + 0x20));
        vu0_q spot = *(vu0_q *)(particle + 0x20);

        if ((u8)changed(x, at_x, y, spot)) {
            ground_z = height_map_lookup(spot);
            floor_z = ground_z > particle_fall_min_floor_height ? ground_z : particle_fall_min_floor_height;
            if ((u8)below(*(f32 *)(particle + 0x28), floor_z)) {
            remove:
                particle_free(particle);
                return;
            }
        }
    }
    *velocity = vu0_sub_z(*velocity, vu0_const_x(0x3B807358));
    *velocity = vu0_set_w(*velocity, vu0_w_float(floor_z + gravity->f[2]));
}
