#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u8 sound_system[][0x80];
u16 sound_voice_handle_serial = 0;

/* Gives an entry of the table the next running number (0 to 1022) and returns the handle made of the number and
 * the index; -1 for no entry. */
s16 sound_voice_make_handle(s32 index) {
    u16 serial;
    u16 *slot;

    if (index == -1) {
        return -1;
    }
    serial = sound_voice_handle_serial;
    sound_voice_handle_serial = serial + 1;
    slot = (u16 *)sound_system[index];
    slot[0x318 / 2] = serial;
    sound_voice_handle_serial = sound_voice_handle_serial % 0x3FF;
    return index | (serial << 6);
}
