/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
extern int func_0047BDC0(vu0_q, f32, f32 *);

/* Returns 1 if func_0047BDC0 accepts the point at moby_rows[1] with radius 6 within distance 96,
   probably an on-screen visibility test. */
int func_00433768(const vu0_q *moby_rows)
{
    vu0_q w = vu0_w_const(0x40C0);
    if (func_0047BDC0(vu0_set_w(moby_rows[1], w), 96.0f, NULL) >= 0)
        return 1;
    return 0;
}
