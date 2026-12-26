#include "common.h"
#include "names/core.h"

extern void snd_queue_command(s32, s32, void *, s32, s32);

/* Queues sound command 0x32 with one word, passing on the completion callback and its argument. */
void snd_queue_command_32(s32 value, s32 callback, s32 callback_arg) {
    s32 payload = value;
    snd_queue_command(0x32, 4, &payload, callback, callback_arg);
}
