#include "common.h"
#include "names/core.h"

extern void snd_queue_command(s32, s32, void *, s32, s32);

// Stores arg0 into a stack local and calls `snd_queue_command` with constants 0x2E and 4.
void snd_queue_command_2e(s32 arg0) {
    s32 local = arg0;
    snd_queue_command(0x2E, 4, &local, 0, 0);
}
