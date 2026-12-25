#include "common.h"

// Store active at +0x530 unless +0x531 is set.

typedef struct Type1 {
    char _p0[0x530];
    u8 f530;
    u8 f531;
} Type1;

/* Sets the active byte unless the menu is marked always active. */
void func_L00_00713270(Type1 *menu, s32 active) {
    if (menu->f531 == 0) {
        menu->f530 = active;
    }
}
