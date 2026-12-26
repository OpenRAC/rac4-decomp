#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern void snd_queue_command_2e(s32 arg0);

// Passes the word at arg1[0] to `snd_queue_command_2e`.
void sound_stream_resume(s32 unused0, s32 *arg1) {
    snd_queue_command_2e(*arg1);
}
