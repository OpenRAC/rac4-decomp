/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x5FC];
    f32 size_scale;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *pvars;
    u8 padB0[0x10];
    vu0_q fC0;
} Moby;

/* A point behind the object, at a distance that grows with its size. */
vu0_q hover_drone_get_point_behind(Moby *moby) {
    Vars *vars = moby->pvars;
    vu0_q direction = moby->fC0;

    direction = vu0_set_z(direction, vu0_const_x(0));
    vu0_unit_xy(&direction);
    return vu0_add_xyz(moby->position, vu0_scale_xyz(direction, vu0_float_x(vars->size_scale * -2.1f)));
}
