#include "common.h"
#include "names/core.h"

extern void snd_queue_command(s32, s32, void *, s32, s32);

/* Sends a 0x17-id, 4-byte message whose payload is the incoming s32 argument. */
void snd_queue_command_17(s32 arg0) {
    s32 scratch = arg0;
    snd_queue_command(0x17, 4, &scratch, 0, 0);
}
