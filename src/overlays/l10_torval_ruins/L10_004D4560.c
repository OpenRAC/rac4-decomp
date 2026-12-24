/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

extern void func_L01_005A1B38(void *);
extern void func_L01_005AE158(void *);
extern void func_004E1F90(s32, s32, void *);
extern void func_L10_004D5498(void *, void *, vu0_q);

/* Updates the object and, when its value rises, plays a sound and spawns an effect towards the target. */
void func_L10_004D4560(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    f32 old;
    u8 scratch[0x30] __attribute__((aligned(16)));

    func_L01_005A1B38(moby);
    old = *(f32 *)(vars + 0x200);
    func_L01_005AE158(moby);
    if (old != *(f32 *)(vars + 0x200) && 0.0f < *(f32 *)(vars + 0x200)) {
        vu0_q *dir = (vu0_q *)(scratch + 0x20);

        *(vu0_q *)(scratch + 0x20) = join(vu0_xy_const(0x3F800000, 0), vu0_z_const(0));
        if (*(u8 **)(vars + 0x218)) {
            vu0_q diff = vu0_sub_xyz(*(vu0_q *)(*(u8 **)(vars + 0x218) + 0x10), *(vu0_q *)(moby + 0x10));
            vu0_q sum;
            s32 bits;
            *dir = diff;
            sum = vu0_sum_xyz(vu0_square(diff), vu0_ones());
            __asm__("qmfc2 %0, %1" : "=r"(bits) : "j"(sum));
            vu0_finish_unit_direction((vu0_q *)(scratch + 0x20), (vu0_q *)scratch, (vu0_q *)(scratch + 0x10), sum, bits);
        }
        func_004E1F90(5, 0, moby);
        func_L10_004D5498(moby, vars, *(vu0_q *)(scratch + 0x20));
    }
}
