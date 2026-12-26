/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x9C];
    s16 classId;
    u8 padBE[2];
    vu0_q axes[3];
} Moby;

typedef struct {
    vu0_q position;
    u8 pad10[0xC0];
    f32 height;
    u8 padD4[0xC];
    Moby *moby;
} Body;

typedef struct {
    u8 pad0[0x2C];
    f32 side;
    f32 up;
} Tuning;

typedef struct {
    u8 pad0[0x60];
    Body body;
    u8 pad150[0x30];
    Tuning tuning;
} CameraData;

typedef struct {
    vu0_q axes[3];
    vu0_q position;
    vu0_q front;
    u8 pad50[0x14];
    Vec3 point;
    CameraData *data;
} Camera;

typedef struct {
    u8 pad0[0xF0];
    s32 f0;
} View;

typedef struct {
    u8 pad0[0x50];
    Camera *camera;
    u8 pad54[0x3C];
    vu0_q up;
    u8 padA0[0xB0];
    View view;
    u8 pad244[0x22C];
} Player;

typedef struct {
    u8 pad0[0x18];
    Moby *moby;
    u8 pad1C[4];
    vu0_q point;
} Hit;

extern Player mp_players[];
extern s32 camera_collision_flags[2];
extern Hit collision_hit;
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];

    return vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved);
}

static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

static __inline__ void set_point(Vec3 *out, vu0_q v) {
    out->x = vec_x(v);
    out->y = vec_y(v);
    out->z = vec_z(v);
}

/* The three axes of something that looks along front, with up as its rough up axis. */
static __inline__ void set_axes(Camera *camera, vu0_q front, vu0_q up) {
    vu0_q *axes = camera->axes;
    vu0_q side = cross(up, front);

    camera->front = front;
    axes[0] = front;
    axes[1] = side;
    axes[2] = cross(front, side);
}

/* Turns a player's camera to the object it follows; when asked, first places it beside the object and in front of walls. */
void camera_face_followed_object(s32 player_index, s32 reposition) {
    Player *player = &mp_players[player_index];
    Camera *camera = player->camera;
    CameraData *data = camera->data;
    Tuning *tuning = &data->tuning;
    Body *body = &data->body;
    View *view = &player->view;
    vu0_q at, front;
    struct { vu0_q q; } up;

    if (reposition) {
        camera->position = vu0_add_xyz(body->position, vu0_turn(join(vu0_z_and_zero(-tuning->side), vu0_load_pair(tuning->up, 0)), body->moby->axes));
        at = vu0_add_xyz(body->position, vu0_scale_xyz(body->moby->axes[2], vu0_load_x(body->height)));
        if (coll_test_line(&at, &camera->position, camera_collision_flags[player_index], view->f0, 0)) {
            Hit *hit = &collision_hit;

            if (hit->moby == NULL || (hit->moby->classId != 0x10C2 && hit->moby->classId != 0x20AE && hit->moby->classId != 0x2064)) {
                s32 near = 0;
                vu0_q way = vu0_sub_xyz(hit->point, at);
                f32 reach = vu0_read_x(length(way));

                if (reach == 0.0f) {
                    camera->position = at;
                    near = 1;
                }
                if (!near) {
                    f32 rate = (reach - 0.5f) / reach;

                    camera->position = vu0_add_xyz(at, vu0_scale_xyz(way, vu0_float_x(rate)));
                }
            }
        }
    }
    set_point(&camera->point, camera->position);
    up.q = player->up;
    at = vu0_add_xyz(vu0_scale_xyz(up.q, vu0_load_x(body->height)), body->position);
    front = vu0_sub_xyz(at, camera->position);
    vu0_normalize(&front);
    vu0_normalize(&up.q);
    set_axes(camera, front, up.q);
}
