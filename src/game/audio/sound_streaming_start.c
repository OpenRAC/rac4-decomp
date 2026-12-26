#include "common.h"
#include "names/core.h"
#include "names/game.h"

s32 snd_init_streaming(s32, s32, s32, s32);
s32 disc_read_callback_install();

/* Starts sound streaming and, if that works, installs the disc read callback. Returns 1 on
   success. */
s32 sound_streaming_start(s32 arg0, s32 arg1) {
    s32 ok;

    ok = 0;
    if (snd_init_streaming(arg1, arg0, 0, 1) != 0) {
        disc_read_callback_install();
        ok = 1;
    }
    return ok;
}
