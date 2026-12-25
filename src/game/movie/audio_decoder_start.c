/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B04E8 (NTSC-U func_003B0348, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern void snd_send_sync_command_3e(s32, s32, s32, s32, s32);
typedef struct { s32 state, type; s32 f8, fC, f10; s32 f14, f18; u8 p1C[0x2C]; s32 f48, f4C; u8 p50[0xC]; s32 f5C; } Type1;
/* Starts audio playback from the sound buffer, with volume settings only for type 3, and marks
   the decoder as playing. */
void audio_decoder_start(Type1 *decoder) {
    if (decoder->type != 3) {
        snd_send_sync_command_3e(decoder->f48, (decoder->f4C / 1024) * 1024, decoder->f48 + decoder->f5C, 0, 0);
    } else {
        snd_send_sync_command_3e(decoder->f48, (decoder->f4C / 1024) * 1024, decoder->f5C, decoder->f14, decoder->f18);
    }
    decoder->state = 2;
}
