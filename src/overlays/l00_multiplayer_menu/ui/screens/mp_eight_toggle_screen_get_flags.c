#include "common.h"
#include "names/levels.h"

// Copy the 20 bytes at +0x260 to dest.

typedef struct EightToggleScreen {
    char _p0[0x260];
    u8 flags[20];
} EightToggleScreen;

/* Copies the menu's 20 flag bytes at 0x260 to the destination. */
void mp_eight_toggle_screen_get_flags(EightToggleScreen *menu, u8 *dest) {
    s32 i;

    for (i = 0; i < 20; i++) {
        dest[i] = menu->flags[i];
    }
}
