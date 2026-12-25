#include "common.h"

extern s32 D_3660F8[];

/* Returns 1 when the object chain for slot player ends in a record with id 0x20AE, otherwise 0 */
s64 func_L01_0064EE58(s32 player) {
    u8 *ptr;
    s64 result;
    s32 t;

    result = 0;
    ptr = (u8 *)D_3660F8[player];
    if (ptr != 0) {
        ptr = *(u8 **)(ptr + 0x2EF4);
        if (ptr != 0) {
            ptr = *(u8 **)(ptr + 0x2B0);
            if (ptr != 0) {
                t = (*(s16 *)(ptr + 0xBC) == 0x20AE);
                result = t;
            }
        }
    }
    return result;
}
