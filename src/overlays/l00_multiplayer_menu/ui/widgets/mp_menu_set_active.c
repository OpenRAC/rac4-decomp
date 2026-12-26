#include "common.h"
#include "names/levels.h"

// Store active at +0x530 unless +0x531 is set.

typedef struct MpMenu {
    char _p0[0x530];
    u8 is_active;
    u8 is_always_active;
} MpMenu;

/* Sets the active byte unless the menu is marked always active. */
void mp_menu_set_active(MpMenu *menu, s32 active) {
    if (menu->is_always_active == 0) {
        menu->is_active = active;
    }
}
