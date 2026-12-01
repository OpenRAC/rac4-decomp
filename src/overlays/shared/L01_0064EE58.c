#include "common.h"

extern s32 D_3660F8[];

/* Returns 1 when the object chain for slot arg0 ends in a record with id 0x20AE, otherwise 0 */
s64 func_L01_0064EE58(s32 arg0) {
    u8 *p;
    s64 res;
    s32 t;

    res = 0;
    p = (u8 *)D_3660F8[arg0];
    if (p != 0) {
        p = *(u8 **)(p + 0x2EF4);
        if (p != 0) {
            p = *(u8 **)(p + 0x2B0);
            if (p != 0) {
                t = (*(s16 *)(p + 0xBC) == 0x20AE);
                res = t;
            }
        }
    }
    return res;
}
