/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

static __inline__ vu0_q set_polar(vu0_q v, f32 angle, f32 length) {
    f32 r[2];
    s32 vf15;
    vu0_sin_cos(angle, r, vf15);
    v = vu0_set_xyz(v, vu0_pack(vu0_pair_floats(r[1] * length, r[0] * length), vu0_pair_const(0, 0)));
    return v;
}
extern u8 *moby_get_motion_vars(void *);
extern void *moby_motion_launch(void *, vu0_q);
/* Calls `moby_motion_launch` with a vector of a length along the object's heading, z up. v is read before it is set, as on the
 * disc: only its w is left. */
void *moby_launch_forward(void *object, f32 length, f32 z) {
    vu0_q v;
    u8 *motion = moby_get_motion_vars(object);
    f32 heading;

    if (motion == 0) {
        return 0;
    }
    heading = *(f32 *)(motion + 0xD0);
    v = set_polar(v, heading, length);
    v = vu0_set_z(v, vu0_float_x(z));
    return moby_motion_launch(object, v);
}
