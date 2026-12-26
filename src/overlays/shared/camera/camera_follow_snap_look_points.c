/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x20];
    vu0_q f20;
    vu0_q f30;
    u8 pad40[0x470 - 0x40];
} Record;

typedef struct {
    u8 pad00[0x70];
    u8 *follow;
    u8 pad74[0x20];
    s32 index;
} Camera;

extern Record mp_players[];
extern void camera_get_target_ground_point(void *, vu0_q *, s32);

/* Resets the follow camera: splits the ground offset along the up vector and places the look points. */
void camera_follow_snap_look_points(Camera *camera) {
    vu0_q saved[1];
    vu0_q buf;
    vu0_q ground, up, height, offset, scale;
    u8 *follow = camera->follow;
    Record *record = &mp_players[camera->index];
    u8 *view;
    u8 *vertical = follow + 0x60;
    u8 *look = follow + 0x180;

    view = (u8 *)record + 0x60;
    camera_get_target_ground_point(record, &buf, 0);
    up = *(vu0_q *)(view + 0x30);
    ground = buf;
    height = vu0_sum_slot_xyz(vu0_mul(ground, up), vu0_ones(), &saved[0]);
    saved[0] = height;
    up = vu0_scale_f(up, vec_x(height));
    ground = vu0_sub_xyz(ground, up);
    *(vu0_q *)(follow + 0x70) = up;
    *(vu0_q *)(follow + 0x60) = ground;
    ground = vu0_add_xyz(ground, *(vu0_q *)(vertical + 0x10));
    *(vu0_q *)(follow + 0x60) = ground;
    scale = vu0_load_x(*(f32 *)(vertical + 0xD0));
    offset = vu0_scale_xyz(*(vu0_q *)(view + 0x20), scale);
    scale = offset;
    scale = vu0_add_xyz(scale, ground);
    *(vu0_q *)(vertical + 0x40) = scale;
    offset = vu0_add_xyz(offset, *(vu0_q *)(follow + 0x60));
    *(vu0_q *)(vertical + 0xB0) = offset;
    qzero(follow + 0x120);
    *(f32 *)(vertical + 0xE8) = 1.0f;
    vertical[0xE4] = 0;
    vertical[0xE5] = 0;
    *(s16 *)(vertical + 0xE6) = 0;
    qzero_f4(follow + 0x100);
    offset = *(vu0_q *)(follow + 0x60);
    qzero_f4(follow + 0xF0);
    *(vu0_q *)(follow + 0xC0) = offset;
    scale = vu0_load_x(*(f32 *)(look + 0x30));
    scale = vu0_scale_xyz(*(vu0_q *)(view + 0x20), scale);
    scale = vu0_add_xyz(scale, offset);
    *(vu0_q *)(vertical + 0x50) = scale;
}
