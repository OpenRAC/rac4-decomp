#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

void mp_screen_close_widgets(void);
void mp_screen_pop_layer(void *);
void mp_menu_play_sound(s32);
extern void *mp_menu_manager;

// Run the two update calls and clear `mp_menu_manager`'s +0x114 byte. When the +0x269
// flag is clear, call `mp_menu_play_sound` with 9 for the modes 1, 4, 8 and 0x40,
// or with 8 for the modes 2, 0x10 and 0x80.
void mp_button_prompt_screen_exit(void *object) {
    s32 mode;
    mp_screen_close_widgets();
    mp_screen_pop_layer(object);
    *(u8 *)((u8 *)mp_menu_manager + 0x114) = 0;
    if (*(u8 *)((u8 *)object + 0x269) == 0) {
        mode = *(s32 *)((u8 *)object + 0x260);
        if (mode == 4 || mode == 1 || mode == 8 || mode == 0x40) {
            mp_menu_play_sound(9);
        } else if (mode == 0x10 || mode == 2 || mode == 0x80) {
            mp_menu_play_sound(8);
        }
    }
}
