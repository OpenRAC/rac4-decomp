#include "common.h"
#include "names/game.h"

/* Stops one voice: a voice in state 7 is cleared at once, and any other active state except 6
   moves to state 4, probably the stop request. */
void sound_voice_stop(void *voice)
{
    u8 *state = (u8 *)voice + 0x10;
    if (*state == 7) {
        *(u32 *)((u8 *)voice + 0x1C) = 0;
        *(u32 *)((u8 *)voice + 0x40) = 0;
        *state = 0;
    } else if (*state != 0 && *state != 6) {
        *state = 4;
    }
}
