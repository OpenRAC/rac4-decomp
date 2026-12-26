#include "common.h"
#include "names/core.h"

extern void snd_queue_command(s32, s32, void *, s32, s32);

/* Queues sound command 0x4E with three words and no callback. */
void snd_queue_command_4e(s32 first, s32 second, s32 third) {
    s32 payload[3];

    payload[0] = first;
    payload[1] = second;
    payload[2] = third;

    snd_queue_command(0x4E, 0xC, payload, 0, 0);
}
