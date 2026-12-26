/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 snd_send_sync_command(s32, s32, s32);

/* Sends sound command 0x4A with no data and waits for it. */
void snd_send_sync_command_4a(void) {
    snd_send_sync_command(0x4A, 0, 0);
}
