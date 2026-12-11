#include "common.h"
#include "pal/object_data.h"

extern f32 func_004748C0(vu0_q, s32, s32, f32, f32);

/* Writes a target position to out: the f10 vector of vars->f1FC when set,
 * else the first vector of the linked object's data with z replaced by
 * func_004748C0's height. Returns 0 unless state 3 and type 8 or 9. */
s32 func_L01_00503E18(u8 *obj, vu0_q *out)
{
    u8 *vars = *(u8 **)(obj + 0xAC);
    vu0_q *info = (vu0_q *)func_0047BBD8(*(PalObject **)(vars + 0x1D8));
    u8 *target;
    f32 z;

    if (obj[0x69] == 3 && (u32)(obj[0x20] - 8) < 2) {
        target = *(u8 **)(vars + 0x1FC);
        if (target != NULL) {
            *out = *(vu0_q *)(target + 0x10);
        } else {
            vu0_q base = *info;
            *out = base;
            z = func_004748C0(base, 0, 0, 0.5f, 32.0f);
            /* qmtc2 takes a 64-bit GPR: widen the bits of z to 64 bits. */
            __asm__ __volatile__("lqc2 $vf1, 0(%0)\n"
                                 "\tqmtc2.ni %1, $vf2\n"
                                 "\tvaddx.z $vf1, $vf0, $vf2x\n"
                                 "\tsqc2 $vf1, 0(%0)"
                                 : : "r"(out), "r"((s64)*(s32 *)&z) : "vf1", "vf2", "memory");
        }
        return 1;
    }
    return 0;
}
