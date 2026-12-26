/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x64];
    f32 x, y, z;
    u8 pad70[0x19];
    u8 hit;
    s16 jump;
} Update;

typedef struct {
    vu0_q position;
    u8 pad10[0x40];
    Update *update;
    u8 pad54[0x1EC];
    void *ignore_moby;
    u8 pad244[0x22C];
} Camera;

extern Camera cameras[];
extern s32 D_002229A8[2];
extern vu0_q D_00242370;
extern s32 coll_sphere_push(vu0_q *, s32, void *, f32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* A vector's length. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_sum_xyz(vu0_square(v), vu0_ones());

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* Moves a camera to a position in steps of at most 0.9 of its radius, pushed out of what it hits; a set flag makes it jump. */
void camera_move_with_collision(s32 index, vu0_q *position, f32 radius) {
    Camera *camera = &cameras[index];
    Update *update = camera->update;
    vu0_q origin, delta;
    s32 steps, i, tries;

    origin = join(vu0_load_xy(update->x, update->y), vu0_load_z(update->z));
    if (update->jump) {
        camera->position = *position;
        update->jump = 0;
    } else {
        delta = vu0_sub_xyz(*position, origin);
        steps = (s32)(length(delta) / (radius * 0.9f)) + 1;
        {
            f32 count = steps;
            struct {
                vu0_q q;
            } step;

            step.q = vu0_scale_xyz(delta, vu0_float_x(1.0f / count));
            *position = origin;
            for (i = 0; i < steps; i++) {
                *position = vu0_add_xyz(*position, step.q);
                tries = 0;
                while (tries < 6) {
                    if (!coll_sphere_push(position, D_002229A8[index], camera->ignore_moby, radius)) {
                        break;
                    }
                    *position = D_00242370;
                    if (!camera->update->hit) {
                        camera->update->hit = 1;
                    }
                    tries++;
                }
            }
        }
        camera->position = *position;
    }
}
