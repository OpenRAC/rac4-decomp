/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 movie_audio_decoder[];
#define D_00221ED8 (D_00221ED8[0])
extern void audio_decoder_send(s32 a);

/* Sends the movie's buffered audio to the sound side. */
void movie_audio_send(void) {
    audio_decoder_send(movie_audio_decoder);
}
