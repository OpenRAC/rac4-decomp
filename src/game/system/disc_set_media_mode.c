#include "common.h"
#include "names/core.h"
#include "names/game.h"

s32 cd_set_media_mode(s32);

/* Calls `cd_set_media_mode` with 2, probably selecting the disc media type. */
void disc_set_media_mode(void) {
    cd_set_media_mode(2);
}
