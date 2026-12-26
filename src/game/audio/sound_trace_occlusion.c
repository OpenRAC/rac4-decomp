/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 pad0[7];
    s32 moby;
    vu0_q position;
} SoundVoice;

extern vu0_q camera_position;
extern vu0_q vector_limit_length(vu0_q, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);

static __inline__ f32 distance_squared(vu0_q *saved, vu0_q a, vu0_q b) {
    vu0_q d = vu0_sub_xyz(a, b);
    *saved = vu0_sum_scheduled_xyz(vu0_square(d), vu0_ones());
    return vu0_read_x(*saved);
}

/* Returns whether the line from the given point to the sound, pulled toward the listener, is
   blocked; 0 when they are more than 30 units apart. */
s32 sound_trace_occlusion(SoundVoice *sound, vu0_q *point, vu0_q *listener) {
    vu0_q saved[1];
    vu0_q target;
    vu0_q offset;

    if (listener == NULL) {
        listener = &camera_position;
    }
    target = vu0_sub_xyz(sound->position, *listener);
    target = vu0_scale_xyz(target, vu0_const_x(0x3F400000));
    offset = vector_limit_length(target, 64.0f);
    target = offset;
    target = vu0_add_xyz(offset, *listener);
    if (900.0f < distance_squared(&saved[0], *point, target)) {
        return 0;
    }
    return coll_test_line(point, &target, 0x82, sound->moby, 0);
}
