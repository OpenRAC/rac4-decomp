#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern int get_thread_id(void);
extern int change_thread_priority(int arg0, int arg1);
extern void usb_input_thread_resume(void);

int mp_saved_thread_priority = 0;

/* Sets up multiplayer menu state: queries the current game/player data, stores the configured value (0x3C) into a global, then finalizes the menu. */
void mp_keyboard_polling_start(void) {
    mp_saved_thread_priority = change_thread_priority(get_thread_id(), 0x3C);
    usb_input_thread_resume();
}
