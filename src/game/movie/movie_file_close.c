/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

s32 snd_cd_sync(s32);
s32 snd_cd_break();

/* Stops the disc stream behind the movie file, waits for the drive and returns 1. */
s32 movie_file_close(void) {
    snd_cd_break();
    snd_cd_sync(0);
    return 1;
}
