#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void mem_copy_quadword_pairs(s32 *, s32 *, s32);
extern s32 game_settings[];
extern s32 audio_group_base_volumes[];
extern s32 audio_group_fade_levels[];
extern s32 audio_group_previous_volumes[];

/* Saves the six group volumes, recomputes them from the setting tables and sets a changed bit
   for each one that differs. */
void sound_update_group_volumes(void) {
    s32 *previous = audio_group_previous_volumes;
    s32 *current = previous - 8;
    s32 i;

    mem_copy_quadword_pairs(previous, current, 0x20);
    current[0] = (audio_group_base_volumes[0] * audio_group_fade_levels[0] * game_settings[4]) >> 20;
    current[1] = (audio_group_base_volumes[1] * audio_group_fade_levels[1] * game_settings[3]) >> 20;
    current[2] = (audio_group_base_volumes[2] * audio_group_fade_levels[2] * game_settings[5]) >> 20;
    current[3] = (audio_group_base_volumes[3] * audio_group_fade_levels[3] * game_settings[4]) >> 20;
    current[4] = (audio_group_base_volumes[4] * audio_group_fade_levels[4] * game_settings[4]) >> 20;
    current[5] = (audio_group_base_volumes[5] * audio_group_fade_levels[5] * game_settings[4]) >> 20;
    {
        s32 *b = current;
        s32 *a = previous;
        s32 *base = current;
        i = 0;
        do {
            s32 x = *a;
            s32 y = *b;
            s32 t;
            a++;
            b++;
            t = x != y;
            base[0x748] = base[0x748] | (t << i);
            i++;
        } while (i < 6);
    }
}
