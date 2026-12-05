/* cflags: -mno-split-addresses */
#include "common.h"

extern void *func_L00_005DEBD0(s32, s32, s32);
extern s32 D_0021E694;
extern s32 D_0021E698;
extern u8 *D_00222614;

// Look up the table entry named by the config and return whether its callback result has a flag set.
s32 func_L06_004C7010(void *arg0, u8 *arg1) {
    u8 *s0;
    u8 *o;
    void *r;

    s0 = D_00222614;
    s0 = s0 + (*(s32 *)(arg1 + 4) << 8);
    r = func_L00_005DEBD0(*(s16 *)(s0 + 0xBC), 0, 0x48);
    o = (u8 *)(*(void *(**)(u8 *))((u8 *)r + 8))(s0);
    if (D_0021E694 == 0) {
        if (D_0021E698 == 0) {
            if (*(s32 *)(o + 0x2B8) != 0) goto one;
            goto zero;
        }
        if (D_0021E698 == 1) {
            if (*(s32 *)(o + 0x2B8) == 0) goto zero;
            if (*(s32 *)(o + 0x2BC) != 0) goto one;
            goto zero;
        }
    }
    if (*(s32 *)(o + 0x2B8) != 0) goto one;
    if (*(s32 *)(o + 0x2BC) != 0) goto one;
zero:
    return 0;
one:
    return 1;
}
