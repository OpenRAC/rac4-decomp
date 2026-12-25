#include "common.h"
#include "names/game.h"

extern s32 D_00222FA8;

void audio_decoder_send(s32);                               /* extern */

/* Sends buffered audio of the decoder at D_00222FA8. */
void func_L00_006817A0(void) {
    audio_decoder_send(D_00222FA8);
}
