#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 sound_streaming_start(s32, s32);
extern s32 sound_bank_stream_init(void);
extern u8 sound_streaming_started_without_banks;
extern u8 sound_bank_streaming_started;
extern u8 iop_extra_modules_loaded;

// When none of the three flags is set, runs `sound_streaming_start`(0x8000, 7) and `sound_bank_stream_init`, and sets
// the second flag.
void sound_bank_streaming_start(void) {
    if (sound_streaming_started_without_banks == 0) {
        if (sound_bank_streaming_started == 0 && iop_extra_modules_loaded == 0) {
            sound_streaming_start(0x8000, 7);
            sound_bank_stream_init();
            sound_bank_streaming_started = 1;
        }
    }
}
