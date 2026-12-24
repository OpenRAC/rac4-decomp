/* cflags: @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x6D0];
    vu0_q points[3];
    vu0_q out;
} Path;

typedef struct {
    u8 pad0[0xAC];
    Path *path;
} Moby;

/* Writes to path->out the point at time t + 40 on the curve through three points 40 apart. */
void func_L01_0050B2A0(Moby *moby, f32 t) {
    Path *path = moby->path;
    f32 x0 = vec_x(path->points[0]);
    f32 x1 = vec_x(path->points[1]);
    f32 x2 = vec_x(path->points[2]);
    f32 y0 = vec_y(path->points[0]);
    f32 y1 = vec_y(path->points[1]);
    f32 y2 = vec_y(path->points[2]);
    f32 x, y, z;

    t += 40.0f;
    x = (x0 - 2.0f * x1 + x2) * (t * t) / 800.0f + (-3.0f * x0 + 4.0f * x1 - x2) * t / 40.0f + x0;
    y = (y0 - 2.0f * y1 + y2) * (t * t) / 800.0f + (-3.0f * y0 + 4.0f * y1 - y2) * t / 40.0f + y0;
    z = vec_z(path->points[2]);
    path->out = vu0_join(vu0_quad_floats(x, y), vu0_pair_mixed(z, 1.0f));
}
