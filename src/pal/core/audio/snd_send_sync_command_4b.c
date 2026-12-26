/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"

extern s32 snd_send_sync_command(s32, s32, void *);

void snd_send_sync_command_4b(void)
{
    snd_send_sync_command(0x4B, 0, NULL);
}
