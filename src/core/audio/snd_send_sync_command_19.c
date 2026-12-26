#include "common.h"
#include "names/core.h"

extern s32 snd_send_sync_command(s32 id, s32 size, void *data);

// Sends a 4-byte message (id 0x19) carrying the argument through `snd_send_sync_command`.
s32 snd_send_sync_command_19(s32 arg0) {
    s32 data;
    data = arg0;
    return snd_send_sync_command(0x19, 4, &data);
}
