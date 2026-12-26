#include "common.h"
#include "names/core.h"

extern void snd_queue_command(s32, s32, void *, s32, s32);

// Send a 4-byte message (id 0x61) carrying the given s32 as its payload.
void snd_queue_command_61(s32 arg0) {
    s32 payload = arg0;
    snd_queue_command(0x61, 4, &payload, 0, 0);
}
