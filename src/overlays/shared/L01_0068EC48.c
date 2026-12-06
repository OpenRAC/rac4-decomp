#include "common.h"

/* Collects the value of each matching table entry into D_368C60, adds the argument's own values, terminates the list with zero words, and returns the table. */
extern s32 D_3660F8[];
extern s32 D_368C60[];

s32 *func_L01_0068EC48(u8 *arg0) {
    s32 i;
    s32 n = 0;
    s32 t1 = *(s32 *)(arg0 + 0x2F14);
    u8 *e;

    for (i = 0; i < 10; i++) {
        e = (u8 *)D_3660F8[i];
        if (e != NULL && *(s32 *)(e + 0x2F14) == t1) {
            u8 *x = *(u8 **)(e + 0x2EF4);
            if (x != NULL) {
                D_368C60[n++] = *(s32 *)(x + 0x2B0);
            } else {
                D_368C60[n++] = *(s32 *)(e + 0x2EF0);
            }
        }
    }
    D_368C60[n] = *(s32 *)(arg0 + 0x2EF0);
    n++;
    arg0 = *(u8 **)(arg0 + 0x2EF4);
    if (arg0 != NULL) {
        D_368C60[n] = *(s32 *)(arg0 + 0x2B0);
        n++;
        D_368C60[n] = 0;
    } else {
        D_368C60[n] = 0;
    }
    return D_368C60;
}
