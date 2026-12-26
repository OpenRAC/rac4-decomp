/* cflags: -G0 */
/* C adapted from rac3-decomp func_003B0B80 (NTSC-U func_003B09E0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern s32 audio_decoder_free_spans();
extern s32 audio_copy_spans_to_iop();
typedef struct { s32 state; u8 p4[0x30]; s32 ring_data; s32 write_position; s32 buffered_bytes; s32 capacity; s32 x44; s32 sound_buffer; s32 sound_buffer_size; s32 sent_bytes; s32 x54; s32 sound_write_position; } AudioDecoder;
extern u32 snd_send_sync_command_40();
/* Feeds PCM audio to the sound buffer: finds the free spans, limits the send to the data waiting
   in the ring, sends it and advances the counters. */
void audio_decoder_send_pcm(s32 *decoder) {
    AudioDecoder *o = (AudioDecoder *)decoder;
    s32 s0, s1, s2, s3;
    s32 n = 0;
    s32 var1, pos;
    s32 v, sz, mod, len, var2;
    s32 t;
    switch (o->state) {
    case 1:
        s0 = o->sound_buffer + o->sent_bytes % o->sound_buffer_size;
        s1 = o->sound_buffer_size - o->sent_bytes;
        s2 = 0;
        s3 = 0;
        break;
    case 2:
        t = snd_send_sync_command_40() & 0xFFFFFF;
        audio_decoder_free_spans(&s0, &s1, &s2, &s3, o, t - o->sound_buffer);
        break;
    case 3:
        return;
    }
    v = o->buffered_bytes;
    sz = v / 1024 * 1024;
    mod = (o->write_position - v + o->capacity) % o->capacity;
    len = o->capacity - mod;
    if (sz < len) len = sz;
    var2 = sz - len;
    var1 = o->ring_data;
    pos = var1 + mod;
    if (s1 + s3 >= 0x400 && len + var2 >= 0x400) {
        n = audio_copy_spans_to_iop(o, s0, s1, s2, s3, pos, len, var1, var2);
    }
    o->buffered_bytes -= n;
    o->sent_bytes += n;
    o->sound_write_position = (o->sound_write_position + n) % o->sound_buffer_size;
}
