#include "common.h"
#include "names/core.h"
#include "names/game.h"

void snd_stop_streaming();                                  /* extern */

/* Calls `snd_stop_streaming` and returns 1. */
s32 sound_streaming_stop(void) {
    snd_stop_streaming();
    return 1;
}
