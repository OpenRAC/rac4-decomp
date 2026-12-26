#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern u8 sound_streaming_started_without_banks;

void sound_streaming_stop();                                  /* extern */

/* When the flag at `sound_streaming_started_without_banks` is set, runs a shutdown call and clears the flag. */
void sound_streaming_stop_without_banks(void) {
    if (sound_streaming_started_without_banks != 0) {
        sound_streaming_stop();
        sound_streaming_started_without_banks = 0U;
    }
}
