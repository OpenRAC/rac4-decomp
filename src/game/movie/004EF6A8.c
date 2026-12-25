/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern s32 D_00221ED8[];
#define D_00221ED8 (D_00221ED8[0])
extern void audio_decoder_send(s32 a);

/* Sends the movie's buffered audio to the sound side. */
void func_004EF6A8(void) {
    audio_decoder_send(D_00221ED8);
}
