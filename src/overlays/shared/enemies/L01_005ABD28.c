/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

static __inline__ vu0_q set_polar(vu0_q v, f32 angle, f32 length) {
    f32 r[2];
    s32 vf15;
    vu0_sin_cos(angle, r, vf15);
    v = vu0_set_xyz(v, vu0_pack(vu0_pair_floats(r[1] * length, r[0] * length), vu0_pair_const(0, 0)));
    return v;
}
extern u8 *func_004765F0(void *);
extern void *func_L01_005ABAF8(void *, vu0_q);
/* Calls func_L01_005ABAF8 with a vector of a length along the object's heading, z up. v is read before it is set, as on the
 * disc: only its w is left. */
void *func_L01_005ABD28(void *object, f32 length, f32 z) {
    vu0_q v;
    u8 *motion = func_004765F0(object);
    f32 heading;

    if (motion == 0) {
        return 0;
    }
    heading = *(f32 *)(motion + 0xD0);
    v = set_polar(v, heading, length);
    v = vu0_set_z(v, vu0_float_x(z));
    return func_L01_005ABAF8(object, v);
}
