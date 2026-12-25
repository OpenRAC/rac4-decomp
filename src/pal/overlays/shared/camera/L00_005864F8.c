/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
extern int func_0047C6F8(vu0_q, f32, f32 *);

/* Returns 1 when func_0047C6F8 finds the sphere of radius 96 around the position at +0x10
   visible to a camera. */
int func_L00_005864F8(const vu0_q *moby)
{
    vu0_q w = vu0_w_const(0x40C0);
    if (func_0047C6F8(vu0_set_w(moby[1], w), 96.0f, NULL) >= 0)
        return 1;
    return 0;
}
