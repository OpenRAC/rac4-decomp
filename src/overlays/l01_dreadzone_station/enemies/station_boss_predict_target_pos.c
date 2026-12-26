/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x6D0];
    vu0_q samples[3];
    vu0_q predicted;
} Path;

typedef struct {
    u8 pad0[0xAC];
    Path *path;
} Moby;

/* Writes to path->out the predicted position frames_ahead frames ahead, from the parabola through three
   positions sampled 20 frames apart (the third is the newest); z is the newest sample's. */
void station_boss_predict_target_pos(Moby *moby, f32 frames_ahead) {
    Path *path = moby->path;
    f32 x0 = vec_x(path->samples[0]);
    f32 x1 = vec_x(path->samples[1]);
    f32 x2 = vec_x(path->samples[2]);
    f32 y0 = vec_y(path->samples[0]);
    f32 y1 = vec_y(path->samples[1]);
    f32 y2 = vec_y(path->samples[2]);
    f32 x, y, z;

    frames_ahead += 40.0f;
    x = (x0 - 2.0f * x1 + x2) * (frames_ahead * frames_ahead) / 800.0f + (-3.0f * x0 + 4.0f * x1 - x2) * frames_ahead / 40.0f + x0;
    y = (y0 - 2.0f * y1 + y2) * (frames_ahead * frames_ahead) / 800.0f + (-3.0f * y0 + 4.0f * y1 - y2) * frames_ahead / 40.0f + y0;
    z = vec_z(path->samples[2]);
    path->predicted = vu0_join(vu0_quad_floats(x, y), vu0_pair_mixed(z, 1.0f));
}
