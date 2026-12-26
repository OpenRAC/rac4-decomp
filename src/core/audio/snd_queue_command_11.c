#include "common.h"
#include "names/core.h"

extern void snd_queue_command(s32, s32, void *, s32, s32);

/* Queues sound command 0x11 with six words, passing on the completion callback and its argument. */
void snd_queue_command_11(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 callback, s32 callback_arg) {
    s32 payload[6];

    payload[0] = arg0;
    payload[1] = arg1;
    payload[2] = arg2;
    payload[3] = arg3;
    payload[4] = arg4;
    payload[5] = arg5;
    snd_queue_command(0x11, 0x18, payload, callback, callback_arg);
}
