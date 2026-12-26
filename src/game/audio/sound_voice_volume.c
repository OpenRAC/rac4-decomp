/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
extern vu0_q camera_position;
typedef struct { s32 pad0; f32 *info; } Slot;
extern s32 sound_distance_volume(const void *, s32, f32, f32, f32);

static __inline__ f32 sqrt_len(vu0_q *saved, vu0_q *second, vu0_q sum) {
    vu0_q root;
    __asm__("vsqrt Q, %1x\n\tsqc2 %1, %0" : "=m"(*saved) : "j"(sum));
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root));
    *second = root;
    return vu0_read_x(root);
}

/* Returns the volume of a voice as heard from the listener (the camera by default), from its
   distance and its falloff settings. */
s32 sound_voice_volume(Slot *voice, vu0_q *source, vu0_q *listener, s32 force_quadratic) {
    union { vu0_q v; f32 f[4]; } saved, second;
    vu0_q d;
    f32 len;
    if (listener == 0) listener = &camera_position;
    d = vu0_sub_xyz(*source, *listener);
    len = sqrt_len(&saved.v, &second.v, vu0_dot_xyz(d, d));
    return sound_distance_volume(voice->info, force_quadratic, len, voice->info[0], voice->info[1]);
}
