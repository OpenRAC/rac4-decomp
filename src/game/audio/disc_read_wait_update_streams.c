/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

s32 snd_dispatch_callbacks(void);
void disc_read_wait(u32 a0);
u32 disc_read_is_busy(void);
void stream_update(void);

/* Calls `disc_read_wait` with the argument, waits for the sound driver, updates the streams, waits
   again and returns whether a disc read is busy. */
s32 disc_read_wait_update_streams(s32 repeat) {
    disc_read_wait((u32) repeat);
    do {

    } while (snd_dispatch_callbacks() != 0);
    stream_update();
    do {

    } while (snd_dispatch_callbacks() != 0);
    return disc_read_is_busy();
}
