#include "common.h"

/* Collects the value of each matching table entry into D_368C60, adds the argument's own values, terminates the list with zero words, and returns the table. */
extern s32 D_3660F8[];
extern s32 D_368C60[];

s32 *func_L01_0068EC48(u8 *hero) {
    s32 i;
    s32 count = 0;
    s32 team = *(s32 *)(hero + 0x2F14);
    u8 *other;

    for (i = 0; i < 10; i++) {
        other = (u8 *)D_3660F8[i];
        if (other != NULL && *(s32 *)(other + 0x2F14) == team) {
            u8 *vehicle = *(u8 **)(other + 0x2EF4);
            if (vehicle != NULL) {
                D_368C60[count++] = *(s32 *)(vehicle + 0x2B0);
            } else {
                D_368C60[count++] = *(s32 *)(other + 0x2EF0);
            }
        }
    }
    D_368C60[count] = *(s32 *)(hero + 0x2EF0);
    count++;
    hero = *(u8 **)(hero + 0x2EF4);
    if (hero != NULL) {
        D_368C60[count] = *(s32 *)(hero + 0x2B0);
        count++;
        D_368C60[count] = 0;
    } else {
        D_368C60[count] = 0;
    }
    return D_368C60;
}
