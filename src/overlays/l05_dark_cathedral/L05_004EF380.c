/* cflags:  */
/* Follow the matched US sibling L05_004EDC00 and PAL L05_004EF810/L05_004F0FD8 at OpenRAC 3181de05; the second local callee differs. */
#include "common.h"

extern void func_L01_004C2760(s32);
extern s32 func_L01_00585BB0(void *);
extern s32 func_L01_00585D40(void *);
extern s32 func_00473A88(void *, s32, s32);

void func_L05_004EF380(u8 *arg0) {
    if (func_L01_00585D40(arg0) == 0) {
        if (arg0[0x20] == 0) {
            func_L01_004C2760((s32)arg0);
        }
        if (arg0[0x20] == 1 && func_L01_00585BB0(arg0) != 0) {
            func_00473A88(arg0, 2, -1);
        }
    }
}
