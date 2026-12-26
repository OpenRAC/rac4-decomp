#include "common.h"
#include "names/core.h"

extern void snd_queue_command(s32, s32, void *, s32, s32);

/* Queues sound command 0x21 with six words, passing on the completion callback and its argument. */
void snd_queue_command_21(s32 p0, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 callback, s32 callback_arg) {
    s32 payload[6];
    payload[0] = p0;
    payload[1] = p1;
    payload[2] = p2;
    payload[3] = p3;
    payload[4] = p4;
    payload[5] = p5;
    snd_queue_command(0x21, 0x18, payload, callback, callback_arg);
}
