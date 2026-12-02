/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_00121FA0(s8 *arg0, s8 *arg1);

/* Searches a list of up to 256 entries for the first whose virtual-call result passes the check against arg0. */
void *func_01EF33D4(s8 *arg0, u8 *arg1) {
    s32 i = 0;
    u8 **list = (u8 **)(*(u8 **)(arg1 + 0x6358) + 8);
    u8 **p;
    u8 *e;
    if (*list != 0) {
        p = list;
        do {
            e = *p;
            p++;
            if (func_00121FA0(((s8 *(*)(u8 *))*(s32 *)(*(u8 **)(e + 0xB0) + 0x3C))(e), arg0) == 0) {
                return e;
            }
            i++;
            if (*p == 0) break;
        } while (i < 0x100);
    }
    return 0;
}
