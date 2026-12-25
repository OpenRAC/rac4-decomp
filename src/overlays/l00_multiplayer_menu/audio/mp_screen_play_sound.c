#include "common.h"
#include "names/levels.h"

// Call func_L00_007647B0(sound_id) unless +0x234 is set, then clear +0x234.

typedef struct Type1 {
    char _p0[0x234];
    u8 f234;
} Type1;

extern void func_L00_007647B0(s32 arg0);

/* Plays sound `sound_id` unless the screen's flag at +0x234 is set, and clears the flag. */
void mp_screen_play_sound(Type1 *screen, s32 sound_id) {
    if (screen->f234 == 0) {
        func_L00_007647B0(sound_id);
    }
    screen->f234 = 0;
}
