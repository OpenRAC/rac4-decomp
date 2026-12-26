#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 movie_audio_decoder;

void audio_decoder_send(s32);                               /* extern */

/* Sends buffered audio of the decoder at `movie_audio_decoder`. */
void audio_decoder_send_level(void) {
    audio_decoder_send(movie_audio_decoder);
}
