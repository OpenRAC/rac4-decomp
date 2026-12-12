#include "common.h"

extern void *func_0046D428(s32 a, s32 b, s32 c);
extern u8 (*D_L08_00222714)[256];
extern s32 D_L08_00222760;
extern u16 *D_L08_00288AA0[];

s32 func_L08_00675DF8(s32 a) {
    u16 *p;
    u8 *s0;
    s32 (**cb)(u8 *);

    if (a == -1) {
        return 0;
    }
    p = D_L08_00288AA0[a];
    if ((a & 0xFF) != 0xFF && D_L08_00222760 >= a && p != 0) {
        do {
            s0 = D_L08_00222714[*p & 0x7FFF];
            if (s0 == 0) {
                break;
            }
            cb = func_0046D428(*(s16 *)(s0 + 0xBC), 0xC, 0x28);
            if (cb != 0) {
                if (cb[5](s0) != 0) {
                    return 1;
                }
            }
            p += 1;
            if ((a & 0xFF) == 0xFF) {
                break;
            }
            if (D_L08_00222760 < a) {
                return 0;
            }
            if (p == 0) {
                return 0;
            }
        } while ((s16)p[-1] >= 0 || p == D_L08_00288AA0[a]);
    }
    return 0;
}
