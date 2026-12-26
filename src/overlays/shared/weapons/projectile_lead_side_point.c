/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} SidePointObserver;

/* A point beside a place, one and a half units to the side as seen from the object, less as the share grows. */
vu0_q projectile_lead_side_point(SidePointObserver *self, vu0_q place, f32 share) {
    u64 xy = vu0_xy_zero();
    vu0_q zw = vu0_z_const(0x3F800000);
    vu0_q away = vu0_sub_xyz(place, self->position);
    vu0_q up = vu0_join(xy, zw);
    vu0_q side = vu0_cross_xyz(away, up, away);
    vu0_q saved[2];
    f32 rest = 1.0f - share;
    vu0_q step = vu0_resize_copy_in(side, 1.5f, saved);

    return vu0_add_xyz(place, vu0_scale_xyz(step, vu0_float_x(rest)));
}
