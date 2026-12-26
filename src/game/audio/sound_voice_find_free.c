#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u8 sound_system_short[];
extern u8 *hero_list_short[];

/* Returns the index of the first free voice, or -1 when the limit is reached. The limit is 42
   voices, or all 52 when the moby belongs to a hero. */
s32 sound_voice_find_free(s32 moby) {
    s32 count;
    s32 i;
    s32 limit;
    u8 *state;
    u8 *sound_state;
    u8 *p;

    limit = 0x2A;
    if (moby != 0) {
        i = 0;
        p = hero_list_short[0];
        while (p == 0 || *(s32 *)(p + 0x2EF0) != moby || p[0x266D] == 0) {
            i++;
            p = hero_list_short[i];
            if (i >= 0xA) {
                goto done;
            }
        }
        limit = 0x34;
    }
done:
    count = 0;
    if (limit != 0) {
        sound_state = sound_system_short;
        if (sound_state[0x2D0] != 0) {
            state = sound_state + 0x2D0;
            do {
                count++;
                if (count >= limit) {
                    break;
                }
                state += 0x80;
            } while (*state != 0);
        }
    }
    return ((count ^ limit) != 0) ? count : -1;
}
