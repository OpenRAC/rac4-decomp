#include "common.h"

// Copy 20 bytes from source to +0x260.

typedef struct Type1 {
    char _p0[0x260];
    u8 f260[20];
} Type1;

/* Copies 20 flag bytes from the source into the menu at 0x260. */
void func_L00_00763480(Type1 *menu, u8 *source) {
    s32 i;

    for (i = 0; i < 20; i++) {
        menu->f260[i] = source[i];
    }
}
