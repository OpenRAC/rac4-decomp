#include "common.h"
#include "names/levels.h"

// Call `mp_menu_play_sound`(sound_id) unless +0x234 is set, then clear +0x234.

typedef struct Type1 {
    char _p0[0x234];
    u8 is_muted;
} Type1;

extern void mp_menu_play_sound(s32 arg0);

/* Plays sound `sound_id` unless the screen's flag at +0x234 is set, and clears the flag. */
void mp_screen_play_sound(Type1 *screen, s32 sound_id) {
    if (screen->is_muted == 0) {
        mp_menu_play_sound(sound_id);
    }
    screen->is_muted = 0;
}
