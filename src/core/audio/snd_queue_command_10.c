/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013CFF8 (NTSC-U func_0013CFF8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* Queues sound command 0x10 with four words and no callback. */
s32 snd_queue_command_10(s32 a, s32 b, s32 c, s32 d) {
    s32 payload[4];
    payload[0] = a;
    payload[1] = b;
    payload[2] = c;
    payload[3] = d;
    return snd_queue_command(0x10, 0x10, payload, 0, 0);
}
