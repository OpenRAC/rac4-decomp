/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
extern int func_0047BDC0(vu0_q, f32, f32 *);

int func_L00_00585B90(const vu0_q *obj)
{
    vu0_q w = vu0_w_const(0x40C0);
    if (func_0047BDC0(vu0_set_w(obj[1], w), 96.0f, NULL) >= 0)
        return 1;
    return 0;
}
