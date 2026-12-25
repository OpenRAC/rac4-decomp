/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    char _p4[0x2C];
    s32 f30;
    char _p34[0x4];
    s32 f38;
    s32 f3C;
    char _p40[0x4];
    s32 f44;
    char _p48[0x8];
    s32 f50;
    char _p54[0x4];
    s32 f58;
    s32 f5C;
};

s32 snd_send_sync_command_3d();

/* Stops audio playback and clears the decoder's state and counters. */
void audio_decoder_reset(Type1 *decoder) {
    snd_send_sync_command_3d();
    decoder->f0 = 0;
    decoder->f30 = 0;
    decoder->f38 = 0;
    decoder->f3C = 0;
    decoder->f44 = 0;
    decoder->f50 = 0;
    decoder->f58 = 0;
    decoder->f5C = 0;
}
