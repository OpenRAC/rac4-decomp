/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct Hero {
    u8 pad0[0x2659];
    u8 gravity_mode;
} Hero;

extern f32 hero_get_point_height(Hero *, vu0_q *);

/* Estimates the top of a rise from position, velocity and gravity per frame, returning its height
   and, through frames_out, the number of frames to reach it. In the other gravity modes the height
   is only approximated from the world z values. */
f32 hero_predict_rise_peak(Hero *hero, vu0_q *position, vu0_q *velocity, s32 *frames_out, f32 gravity) {
    s32 frames;
    s32 local_frames;
    f32 apex_z;

    switch (hero->gravity_mode) {
    case 0:
        frames = (s32)(vu0_lane_z(*velocity) / gravity);
        apex_z = vu0_lane_z(*position) + vu0_lane_z(*velocity) * (f32)frames - (f32)((frames * frames + frames) >> 1) * gravity;
        if (frames_out != 0) {
            *frames_out = frames;
        }
        return apex_z;
    case 1:
    case 2:
        local_frames = (s32)(hero_get_point_height(hero, velocity) / gravity);
        if (frames_out != 0) {
            *frames_out = local_frames;
        }
        return vu0_lane_z(*position) + vu0_lane_z(*velocity) * 0.5f;
    }
    return 0.0f;
}
