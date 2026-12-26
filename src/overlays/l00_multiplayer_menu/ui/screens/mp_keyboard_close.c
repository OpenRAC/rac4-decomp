#include "common.h"
#include "names/levels.h"

void mp_screen_close_widgets(void);
void mp_screen_close_frame(void *);
void mp_screen_pop_layer(void *);
void mp_menu_play_sound(s32);

// Run the three update calls; when the +0x264 flag is set, call
// `mp_menu_play_sound` with 0xC when the +0x274 halfword is nonzero, otherwise
// with 0xB.
void mp_keyboard_close(void *object) {
    mp_screen_close_widgets();
    mp_screen_close_frame(object);
    mp_screen_pop_layer(object);
    if (*((u8 *)object + 0x264) != 0) {
        if (*(s16 *)((u8 *)object + 0x274) != 0) {
            mp_menu_play_sound(0xC);
            return;
        }
        mp_menu_play_sound(0xB);
    }
}
