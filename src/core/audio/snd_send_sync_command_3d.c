/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 snd_send_sync_command(s32, s32, s32);

/* Sends sound command 0x3D with no data and waits for it. */
void snd_send_sync_command_3d(void) {
    snd_send_sync_command(0x3D, 0, 0);
}
