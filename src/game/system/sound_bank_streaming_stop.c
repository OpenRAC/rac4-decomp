#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern u8 sound_bank_streaming_started;
extern s32 D_0021DD4C;
extern s32 D_0021DD48;

void sound_bank_stream_shutdown();                                  /* extern */
void sound_streaming_stop();                                  /* extern */

/* When the flag at `sound_bank_streaming_started` is set, runs two shutdown calls, clears two counters and clears
   the flag. */
void sound_bank_streaming_stop(void) {
    if (sound_bank_streaming_started != 0) {
        sound_bank_stream_shutdown();
        sound_streaming_stop();
        D_0021DD4C = 0;
        D_0021DD48 = 0;
        sound_bank_streaming_started = 0U;
    }
}
