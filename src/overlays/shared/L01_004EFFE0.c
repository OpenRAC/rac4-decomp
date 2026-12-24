/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern f32 func_00474818(vu0_q, vu0_q, s32, s32, f32);
extern void func_L01_004F2070(f32, u8 *, u8 *);
extern vu0_q D_00242380;

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Hits what stands a little in front of a moby, harder the nearer it is, where the ground is flat enough. */
void func_L01_004EFFE0(u8 *moby, u8 *arg1) {
    s32 kind = (*(u8 **)(moby + 0xB8))[0x20];
    vu0_q pos;
    f32 t;

    if (kind < 6) {
        if (kind >= 3) {
            return;
        }
    }
    {
        pos = vu0_add_xyz(*(vu0_q *)(moby + 0x10), vu0_scale_xyz(*(vu0_q *)(moby + 0xE0), vu0_const_x(0x3F59999A)));
        t = func_00474818(pos, vu0_sub_xyz(pos, join(vu0_xy_const(0, 0), vu0_z_const(0x3E800000))), 6, 0, 1.5f);
        if (t < 1.0f) {
            vu0_normalize(&D_00242380);
            if (vu0_lane_z(D_00242380) > 0.6f) {
                func_L01_004F2070((1.0f - t) * 0.25f, moby, arg1);
            }
        }
    }
}
