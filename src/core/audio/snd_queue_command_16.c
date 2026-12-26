#include "common.h"
#include "names/core.h"

extern void snd_queue_command(s32, s32, void *, s32, s32);

// Sends a 4-byte message (id 0x16) whose payload is arg0.
void snd_queue_command_16(s32 arg0) {
    s32 v = arg0;
    snd_queue_command(0x16, 4, &v, 0, 0);
}
