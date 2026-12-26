#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern void snd_queue_command_4c(s32 p0, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7, s64 p8);

/* Sends a user command to the sound driver through `snd_queue_command_4c` with the magic number
   0xBFE87362, code 8, three values, a callback and its argument. */
void snd_queue_sound_memory_transfer(s32 arg0, s32 arg1, s32 arg2, s32 callback, s64 callback_arg) {
    snd_queue_command_4c(0xBFE87362, 8, arg0, arg1, arg2, 0, 0, callback, callback_arg);
}
