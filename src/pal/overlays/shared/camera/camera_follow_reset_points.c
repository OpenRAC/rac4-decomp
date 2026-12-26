/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x40];
    vu0_q f40;
    u8 pad50[0x30];
    vu0_q f80;
    u8 pad90[0x470 - 0x90];
} Record;

typedef struct {
    u8 pad00[0x30];
    vu0_q f30;
    u8 pad40[0x30];
    u8 *follow;
    u8 pad74[0x12];
    s16 f86;
    u8 pad88[0xC];
    s32 index;
} Camera;

extern Record player_records[];

/* When the camera field at 0x86 is zero, rebuilds the follow data look points along the player's
   up axis from the player position and shifts the stored arm points by the same step. */
void camera_follow_reset_points(Camera *camera) {
    if (camera->f86 == 0) {
        vu0_q saved[1];
        s32 acc;
        vu0_q ground, up, height, offset, look, delta;
        Record *record = &player_records[camera->index];
        u8 *follow = camera->follow;
        u8 *vertical = follow + 0x60;

        up = vu0_scale_xyz(record->f80, vu0_const_x(0xBF800000)); /* -1.0f */
        ground = record->f40;
        *(vu0_q *)(follow + 0x60) = ground;
        *(vu0_q *)(follow + 0xC0) = ground;
        height = vu0_sum_acc(vu0_mul(ground, up), vu0_ones(), acc);
        saved[0] = height;
        *(vu0_q *)(vertical + 0x10) = vu0_scale_xyz(up, vu0_float_x(vu0_read_x(height)));
        *(vu0_q *)(vertical + 0x90) = vu0_zero_r();
        *(vu0_q *)(vertical + 0xA0) = vu0_zero_r();
        *(vu0_q *)(vertical + 0xC0) = vu0_zero_r();
        look = vu0_scale_xyz(up, vu0_load_x(*(f32 *)(follow + 0x1B0)));
        *(vu0_q *)(vertical + 0x50) = vu0_add_xyz(look, *(vu0_q *)(follow + 0x60));
        offset = vu0_scale_xyz(up, vu0_load_x(*(f32 *)(vertical + 0xD0)));
        *(vu0_q *)(vertical + 0xB0) = vu0_add_xyz(offset, *(vu0_q *)(follow + 0x60));
        *(vu0_q *)(follow + 0xA0) = *(vu0_q *)(follow + 0x110);
        offset = *(vu0_q *)(follow + 0xB0);
        delta = vu0_sub_xyz(camera->f30, *(vu0_q *)(vertical + 0x50));
        *(vu0_q *)(follow + 0x180) = delta;
        *(vu0_q *)(follow + 0x190) = delta;
        *(vu0_q *)follow = camera->f30;
        *(vu0_q *)(follow + 0x230) = vu0_add_xyz(offset, delta);
        *(s32 *)(follow + 0x260) = 0;
    }
}
