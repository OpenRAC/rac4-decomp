/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B07C0 (NTSC-U func_003B0620, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

extern s32 func_004F0220(void);
extern void func_004EFE28(s32 *);
extern void func_004EFFB0(s32 *);
/* Sends buffered audio according to the decoder's type, when the decoder is active. */
void audio_decoder_send(s32 *decoder) {
    if (decoder[0] != 0) {
        s32 type = decoder[1];
        if (type == 4) func_004F0220();
        else if (type == 2) func_004EFE28(decoder);
        else if (type == 3) func_004EFFB0(decoder);
    }
}
