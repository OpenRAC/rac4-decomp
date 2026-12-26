#include "common.h"
#include "names/core.h"

extern void snd_queue_command(s32, s32, void *, s32, s32);

// Send a 4-byte message whose payload is the given value.
void snd_queue_command_06_no_callback(s32 arg0) {
    u8 scratch[0x10];
    *(s32 *)scratch = arg0;
    snd_queue_command(6, 4, scratch, 0, 0);
}
