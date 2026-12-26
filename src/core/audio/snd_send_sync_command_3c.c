#include "common.h"
#include "names/core.h"

s32 snd_send_sync_command(s32, s32, s32);

/* Sends sound command 0x3C with no data and waits for it. */
void snd_send_sync_command_3c(void) {
    snd_send_sync_command(0x3C, 0, 0);
}
