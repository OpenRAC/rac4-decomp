/* Not matching yet: BYTES 17/76 (10 words differ) (tools/try_func.py func_L01_0052E790 --diff). Not part of the build. */
/* cflags: -G8 -fno-schedule-insns */
#include "common.h"
#include "vu0.h"

extern s32 D_0023F674[];
extern u8 D_003B40B0[];
extern vu0_q D_003B40F0[];
extern s32 D_0022FEA4[];
vu0_q *D_0021E300 = 0;
vu0_q *D_0021E320 = 0;
vu0_q *D_0021E340 = 0;

static inline void copy_point(vu0_q *to, const vu0_q *from)
{
    *to = *from;
}

/* Copies the point for the current limit and selects the common table. */
void func_L01_0052E790(void) {
    s32 lim = D_0023F674[0];
    vu0_q *from;

    if (lim >= 0x834) {
        from = D_0021E340;
    } else if (lim >= 0x60E) {
        from = D_0021E320;
    } else {
        from = D_0021E300;
    }
    copy_point(D_003B40F0, from);
    D_0022FEA4[0] = (s32)D_003B40B0;
}
