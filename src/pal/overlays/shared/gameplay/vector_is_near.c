/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/levels.h"

/* Test all three absolute differences against 0.001f. In the VU MAC
 * flags, a zero or negative result accepts that coordinate. */
s32 vector_is_near(const vu0_q *a, const vu0_q *b)
{
    s32 flags;
    vu0_q rhs = *b;
    s64 tolerance = 0x3A83126F;

    __asm__("lqc2 $vf1, %2\n\t"
            "vsub.xyz $vf1, $vf1, %1\n\t"
            "qmtc2 %3, %1\n\t"
            "vabs.xyz $vf1, $vf1\n\t"
            "vsubx.xyz $vf0, $vf1, %1x\n\t"
            "vnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\t"
            "cfc2 %0, $vi17"
            : "=r"(flags), "+j"(rhs)
            : "m"(*a), "r"(tolerance) : "vf1");
    return ((flags | (flags >> 4)) & 0xE) == 0xE;
}
