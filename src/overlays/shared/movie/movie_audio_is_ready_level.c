#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 movie_audio_decoder;

void audio_decoder_is_ready(s32);                               /* extern */

/* Calls `audio_decoder_is_ready` on the movie audio decoder at `movie_audio_decoder`. */
void movie_audio_is_ready_level(void) {
    audio_decoder_is_ready(movie_audio_decoder);
}
