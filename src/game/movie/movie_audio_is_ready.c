/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 audio_decoder_is_ready(s32);
extern s32 movie_audio_decoder_short_view[];
#define D_221ED8 (D_221ED8_[0])

/* Calls `audio_decoder_is_ready` on the movie's audio decoder. */
s32 movie_audio_is_ready(void) {
    return audio_decoder_is_ready(movie_audio_decoder_short);
}
