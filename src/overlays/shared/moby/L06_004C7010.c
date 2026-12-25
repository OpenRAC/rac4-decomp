/* cflags: -mno-split-addresses */
#include "common.h"

extern void *func_L00_005DEBD0(s32, s32, s32);
extern s32 D_0021E694;
extern s32 D_0021E698;
extern u8 *D_00222614;

/* Calls the class callback of the object the path moves to get its riders and returns whether
   the required ones are on it, one or two depending on the game mode. */
s32 func_L06_004C7010(void *moby, u8 *vars) {
    u8 *other;
    u8 *state;
    void *class_table;

    other = D_00222614;
    other = other + (*(s32 *)(vars + 4) << 8);
    class_table = func_L00_005DEBD0(*(s16 *)(other + 0xBC), 0, 0x48);
    state = (u8 *)(*(void *(**)(u8 *))((u8 *)class_table + 8))(other);
    if (D_0021E694 == 0) {
        if (D_0021E698 == 0) {
            if (*(s32 *)(state + 0x2B8) != 0) goto one;
            goto zero;
        }
        if (D_0021E698 == 1) {
            if (*(s32 *)(state + 0x2B8) == 0) goto zero;
            if (*(s32 *)(state + 0x2BC) != 0) goto one;
            goto zero;
        }
    }
    if (*(s32 *)(state + 0x2B8) != 0) goto one;
    if (*(s32 *)(state + 0x2BC) != 0) goto one;
zero:
    return 0;
one:
    return 1;
}
