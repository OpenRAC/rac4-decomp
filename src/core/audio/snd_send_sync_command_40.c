/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 snd_send_sync_command(s32, s32, s32);

/* Sends sound command 0x40 with no data and waits for it. */
s32 snd_send_sync_command_40(void) {
    return snd_send_sync_command(0x40, 0, 0);
}
