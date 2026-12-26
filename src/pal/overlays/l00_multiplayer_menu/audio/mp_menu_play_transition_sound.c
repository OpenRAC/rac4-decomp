#include "common.h"
#include "names/pal/levels.h"

extern s32 mp_menu_play_sound(s32 identifier);

/* Plays the sound that goes with a change from menu page `from` to page `to`; pairs not listed
   stay silent. */
void mp_menu_play_transition_sound(void *unused, s64 from, s64 to)
{
    s32 sound_id = -1;
    if (from == 29 && to == 27)
        sound_id = 45;
    else if (from == 3 && to == 27)
        sound_id = 62;
    else if (from == 19 && to == 27)
        sound_id = 68;
    else if (from == 32 && to == 27)
        sound_id = 72;
    else if (from == 29 && to == 3)
        sound_id = 78;
    else if (from == 29 && to == 19)
        sound_id = 79;
    else if (from == 29 && to == 32)
        sound_id = 80;
    else if (from == 5 && to == 27)
        sound_id = 55;
    else if (from == 6 && to == 27)
        sound_id = 55;
    else if (from == 6 && (to == 8 || to == 5))
        sound_id = 59;
    else if (from == 7 && to == 27)
        sound_id = 55;
    else if (from == 8 && to == 27)
        sound_id = 55;
    else if (from == 9 && to == 27)
        sound_id = 55;
    else if (from == 9 && (to == 8 || to == 5))
        sound_id = 61;
    else if (from == 10 && (to == 8 || to == 5))
        sound_id = 57;
    else if (from == 36 && to == 27)
        sound_id = 74;
    else if (from == 16 && to == 15)
        sound_id = 75;
    else if (from == 29 && to == 16)
        sound_id = 77;
    if (sound_id != -1) {
        mp_menu_play_sound(sound_id);
    }
}
