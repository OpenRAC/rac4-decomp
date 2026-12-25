/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"
extern int func_0047C6F8(vu0_q, f32, f32 *);
extern void moby_emit_smoke_and_ash_around(u8 *, f32);

/* In state 2, emits smoke and ash from the moby while a sphere one unit above it passes the
   camera test. */
void func_L01_00501388(u8 *moby)
{
    s32 state = moby[0x20];
    vu0_q center;
    if (state < 0) return;
    if (state < 2) return;
    if (state != 2) return;
    center = vu0_set_w(*(vu0_q *)(moby + 0x10), vu0_w_const(0x3F80));
    center = vu0_add_z(center, vu0_scalar(0x3F800000));
    if (func_0047C6F8(center, 100.0f, NULL) != -1)
        moby_emit_smoke_and_ash_around(moby, 0.35f);
}
