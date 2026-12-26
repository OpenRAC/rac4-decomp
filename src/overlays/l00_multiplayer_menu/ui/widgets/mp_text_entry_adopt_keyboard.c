#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct MpMenuManager MpMenuManager;
typedef struct MpTextEntryScreen MpTextEntryScreen;
struct MpMenuManager {
    char _p0[0xB4];
    s32 keyboard;
};
struct MpTextEntryScreen {
    char _p0[0x268];
    s32 keyboard;
    char _p26C[0xD];
    s8 keyboard_type;
};

s8 func_00741758(s32);
extern MpMenuManager *mp_menu_manager;

/* Takes the menu's keyboard and returns its current type, which it also stores on the screen. */
s32 mp_text_entry_adopt_keyboard(MpTextEntryScreen *screen) {
    s32 keyboard;
    s8 keyboard_type;

    keyboard = mp_menu_manager->keyboard;
    screen->keyboard = keyboard;
    keyboard_type = func_00741758(keyboard);
    screen->keyboard_type = keyboard_type;
    return keyboard_type & 0xFF;
}
