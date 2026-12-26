#include "common.h"
#include "names/core.h"

extern void snd_queue_command(s32, s32, void *, s32, s32);

// Send a 4-byte message (id 0xB) through `snd_queue_command`, with the argument as its payload.
void snd_queue_command_0b(s32 arg0) {
    s32 payload = arg0;
    snd_queue_command(0xB, 4, &payload, 0, 0);
}
