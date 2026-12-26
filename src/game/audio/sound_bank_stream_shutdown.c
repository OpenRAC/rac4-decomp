#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void snd_send_sync_command_4c(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6);
extern s32 sound_bank_stream_state_short_view[];
#define D_20B9C0 (D_20B9C0_[0])

// Clears bit 0 of `sound_bank_stream_state_short` after calling `snd_send_sync_command_4c` with 0xBFE87362 and 0xB; returns 1 if that bit was set, else 0.
s32 sound_bank_stream_shutdown(void) {
    if (sound_bank_stream_state_short & 1) {
        snd_send_sync_command_4c(0xBFE87362, 0xB, 0, 0, 0, 0, 0);
        sound_bank_stream_state_short &= ~1;
        return 1;
    }
    return 0;
}
