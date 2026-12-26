/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x6D0];
    vu0_q points[3];
    vu0_q position;
} PathVars;

typedef struct {
    u8 pad0[0xAC];
    PathVars *vars;
} Moby;

/* Place the object on the curve through its three points. */
void station_boss_predict_target_pos(Moby *moby, f32 t) {
    PathVars *vars = moby->vars;
    f32 x0 = vec_x(vars->points[0]);
    f32 y0 = vec_y(vars->points[0]);
    f32 x1 = vec_x(vars->points[1]);
    f32 y1 = vec_y(vars->points[1]);
    f32 x2 = vec_x(vars->points[2]);
    f32 y2 = vec_y(vars->points[2]);
    f32 z = vec_z(vars->points[2]);
    f32 x;
    f32 y;

    t += 34.0f;
    x = (x0 - x1 * 2.0f + x2) * (t * t) / 578.0f + (x0 * -3.0f + x1 * 4.0f - x2) * t / 34.0f + x0;
    y = (y0 - y1 * 2.0f + y2) * (t * t) / 578.0f + (y0 * -3.0f + y1 * 4.0f - y2) * t / 34.0f + y0;
    vars->position = vu0_join(vu0_pair_mixed(x, y), vu0_pair_mixed(z, 1.0f));
}
