/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct AudioDecoder AudioDecoder;
struct AudioDecoder {
    s32 state;
    char _p4[0x2C];
    s32 header_bytes;
    char _p34[0x4];
    s32 write_position;
    s32 buffered_bytes;
    char _p40[0x4];
    s32 total_bytes;
    char _p48[0x8];
    s32 sent_bytes;
    char _p54[0x4];
    s32 sound_write_position;
    s32 f5C;
};

s32 snd_send_sync_command_3d();

/* Stops audio playback and clears the decoder's state and counters. */
void audio_decoder_reset(AudioDecoder *decoder) {
    snd_send_sync_command_3d();
    decoder->state = 0;
    decoder->header_bytes = 0;
    decoder->write_position = 0;
    decoder->buffered_bytes = 0;
    decoder->total_bytes = 0;
    decoder->sent_bytes = 0;
    decoder->sound_write_position = 0;
    decoder->f5C = 0;
}
