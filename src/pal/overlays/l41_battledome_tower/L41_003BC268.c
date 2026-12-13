/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
extern int func_0047C6F8(vu0_q, f32, f32 *);

int func_L41_003BC268(const vu0_q *pos, f32 range)
{
    vu0_q w = vu0_w_const(0x4080);
    if (~func_0047C6F8(vu0_set_w(*pos, w), range, NULL) < 0)
        return 1;
    return 0;
}
