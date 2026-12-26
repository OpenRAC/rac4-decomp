#include "common.h"
#include "names/core.h"

extern void snd_queue_command(s32 a0, s32 a1, void *a2, s32 a3, s64 t0);

/* Queues sound command 0x2C with eight words, packing arguments 2 to 5 as two pairs of
   halfwords, and passes on the callback and its argument. */
void snd_queue_command_2c(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 callback, s64 callback_arg) {
    s32 payload[8];
    s32 pair_low;
    s32 pair_high;
    pair_high = ((u32)arg5 << 16) | (arg3 & 0xFFFF);
    pair_low = ((u32)arg4 << 16) | (arg2 & 0xFFFF);
    payload[0] = arg0;
    payload[1] = arg1;
    payload[2] = pair_low;
    payload[3] = pair_high;
    payload[4] = arg6;
    payload[5] = arg7;
    payload[6] = arg8;
    payload[7] = arg9;
    snd_queue_command(0x2C, 0x20, payload, callback, callback_arg);
}
