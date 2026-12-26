/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

s32 snd_send_sync_command_3c();

/* Frees the audio decoder's sound buffer and returns 1. */
s32 audio_decoder_destroy(void) {
    snd_send_sync_command_3c();
    return 1;
}
