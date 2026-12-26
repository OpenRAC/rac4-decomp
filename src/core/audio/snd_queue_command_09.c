#include "common.h"
#include "names/core.h"

extern void snd_queue_command(s32, s32, void *, s32, s32);

// Send an 0x8-byte message (two words) through `snd_queue_command`: id 9, length 8,
// with the payload being the two incoming words.
void snd_queue_command_09(s32 arg0, s32 arg1) {
    s32 buf[2];
    buf[0] = arg0;
    buf[1] = arg1;
    snd_queue_command(9, 8, buf, 0, 0);
}
