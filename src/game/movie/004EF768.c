/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 snd_send_sync_command_3c();

/* Frees the audio decoder's sound buffer and returns 1. */
s32 func_004EF768(void) {
    snd_send_sync_command_3c();
    return 1;
}
