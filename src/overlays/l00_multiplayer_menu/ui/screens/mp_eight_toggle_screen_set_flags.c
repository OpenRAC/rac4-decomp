#include "common.h"
#include "names/levels.h"

// Copy 20 bytes from source to +0x260.

typedef struct EightToggleScreen {
    char _p0[0x260];
    u8 flags[20];
} EightToggleScreen;

/* Copies 20 flag bytes from the source into the menu at 0x260. */
void mp_eight_toggle_screen_set_flags(EightToggleScreen *menu, u8 *source) {
    s32 i;

    for (i = 0; i < 20; i++) {
        menu->flags[i] = source[i];
    }
}
