/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"
extern int func_0047C6F8(vu0_q, f32, f32 *);
extern void moby_emit_smoke_and_ash(u8 *, f32);

/* While the state byte is 2 and a sphere above the moby passes the camera test, emits smoke and
   ash from it. */
void func_L01_004FC498__pal(u8 *moby)
{
    s32 state = moby[0x20];
    vu0_q pos;
    if (state < 0) return;
    if (state < 2) return;
    if (state != 2) return;
    pos = vu0_set_w(*(vu0_q *)(moby + 0x10), vu0_w_const(0x3F80));
    pos = vu0_add_z(pos, vu0_scalar(0x3F800000));
    if (func_0047C6F8(pos, 100.0f, NULL) != -1)
        moby_emit_smoke_and_ash(moby, 0.35f);
}
