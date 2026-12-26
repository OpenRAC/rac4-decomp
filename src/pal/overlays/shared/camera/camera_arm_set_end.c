/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x60];
    u8 f60[0x50];
    vu0_q pivot;
    u8 padC0[0x80];
    u8 *f140;
    u8 pad144[0x3C];
    vu0_q arm;
    u8 pad190[0x80];
    u8 sweep[0x30];
} CameraFollowData;

typedef struct {
    u8 pad0[0x30];
    f32 shortening;
    s16 hold_timer;
    u8 pad36[2];
    s16 f38;
} CameraSweep;

typedef struct {
    u8 pad0[0x70];
    CameraFollowData *follow_data;
    u8 pad74[0x20];
    s32 player_index;
} Camera;

extern u8 player_records[];

static __inline__ f32 length_of(vu0_q squared) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(squared, vu0_ones()), saved));
}

static __inline__ f32 length(const vu0_q *v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(*v), vu0_ones()), saved));
}

/* v with a given length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_open_in(v, length, saved);
}

/* Sets the camera's arm to reach a new end point and notes how much shorter it now is than it
   should be; it does not let the arm lengthen at once and keeps it at least 0.2 long. */
s32 camera_arm_set_end(Camera *camera, vu0_q *end, s32 inside_shape, s32 pushed) {
    CameraFollowData *follow = camera->follow_data;
    u8 *hero = player_records + camera->player_index * 0x470;
    vu0_q *arm = &follow->arm;
    u8 *point = follow->f60;
    CameraSweep *sweep = (CameraSweep *)follow->sweep;
    vu0_q way;
    f32 before;
    f32 now;

    before = length(arm);
    way = vu0_sub_xyz(*end, *(vu0_q *)(point + 0x50));
    *arm = vu0_copy(way);
    if (sweep->f38 != 0) {
        *arm = resized(*arm, ((f32 *)arm)[11] - sweep->shortening);
        return pushed;
    }
    now = length_of(vu0_square(way));
    if (hero[0x12B] != 2 && __builtin_fabsf(*(f32 *)(*(u8 **)(hero + 0x134) + 0x100)) > 0.05f && pushed != 0) {
        sweep->hold_timer = 0x719;
        now -= 0.09f;
    }
    if (inside_shape == 0 && *(s32 *)(hero + 0x104) != 2 && before < now) {
        *arm = vu0_scale_xyz(*arm, vu0_float_x(before / now));
        sweep->shortening = ((f32 *)arm)[11] - before;
        return pushed;
    }
    if (now < 0.2f) {
        if (now <= 0.0001f) {
            *arm = vu0_scale_xyz(*(vu0_q *)(*(u8 **)(point + 0xE0) + 0xC0), vu0_const_x(0xBE4CCCCD));
        } else {
            *arm = vu0_scale_xyz(*arm, vu0_float_x(0.2f / now));
        }
        now = 0.2f;
    }
    sweep->shortening = ((f32 *)arm)[11] - now;
    return 1;
}
