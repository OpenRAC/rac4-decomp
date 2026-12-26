/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 snd_send_sync_command(s32, s32, s32);

/* Sends sound command 0x5B with no data and waits for it. */
s32 snd_send_sync_command_5b(void) {
    return snd_send_sync_command(0x5B, 0, 0);
}
