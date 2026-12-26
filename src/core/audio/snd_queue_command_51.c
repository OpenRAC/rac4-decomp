#include "common.h"
#include "names/core.h"

extern void snd_queue_command(s32, s32, void *, s32, s32);

// Packs its two arguments into a stack buffer and passes it to `snd_queue_command`.
void snd_queue_command_51(s32 arg0, s32 arg1) {
    s32 buf[2];

    buf[0] = arg0;
    buf[1] = arg1;
    snd_queue_command(0x51, 8, buf, 0, 0);
}
