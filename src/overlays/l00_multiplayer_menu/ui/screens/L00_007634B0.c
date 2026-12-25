#include "common.h"

// Copy the 20 bytes at +0x260 to dest.

typedef struct Type1 {
    char _p0[0x260];
    u8 f260[20];
} Type1;

/* Copies the menu's 20 flag bytes at 0x260 to the destination. */
void func_L00_007634B0(Type1 *menu, u8 *dest) {
    s32 i;

    for (i = 0; i < 20; i++) {
        dest[i] = menu->f260[i];
    }
}
