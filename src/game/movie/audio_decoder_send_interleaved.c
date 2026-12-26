/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 state;
    u8 p4[0x14];
    s32 channel_count;
    s32 interleave_size;
    u8 p20[0x14];
    s32 ring_data;
    s32 write_position;
    s32 buffered_bytes;
    s32 capacity;
    u8 p44[0xC];
    s32 sent_bytes;
    u8 p54[0xC];
    s32 sound_write_position;
} AudioDecInterleavedView;

typedef struct {
    u8 pad[0x7F00];
    u8 buf[0x100];
} AudioStagingArea;

extern u8 audio_interleave_block_buffer[];
extern AudioStagingArea audio_decoder_staging_area;
extern s32 snd_send_sync_command_5b(void);
extern void audio_decoder_send_block(u8 *, s32, s32, s32);

/* Writes the flags of a sound block. */
static __inline__ void set_flags(u8 *flags, s32 value) {
    *flags = value;
}

/* Sends buffered interleaved audio: gathers 0x100 bytes per channel into a staging buffer, sets flag bytes at the ends of
 * each 0x1000 byte loop and sends the block. */
void audio_decoder_send_interleaved(s32 *decoder_ptr) {
    AudioDecInterleavedView *decoder = (AudioDecInterleavedView *)decoder_ptr;
    s32 pending = 0;
    s32 channel, byte_index, gathered;
    u8 *source;

    switch (decoder->state) {
    case 1:
        if (decoder->buffered_bytes < 0x1000) {
            return;
        }
        pending = 0x1000 - decoder->sent_bytes;
        break;
    case 2:
        pending = (snd_send_sync_command_5b() - decoder->sound_write_position) & 0xFFF;
        break;
    case 3:
        return;
    }
    while (pending >= 0x100 && decoder->buffered_bytes >= decoder->channel_count << 8) {
        s32 pending_after = pending - 0x100;

        for (channel = 0; channel < decoder->channel_count; channel++) {
            AudioStagingArea *staging = &audio_decoder_staging_area;
            u8 *block = staging->buf;
            u8 *dest = &audio_interleave_block_buffer[0];
            s32 size = 0x1000;

            gathered = 0;
            source = (u8 *)decoder->ring_data + (decoder->write_position - decoder->buffered_bytes + decoder->capacity) % decoder->capacity;
            source += channel * decoder->interleave_size;
            do {
                for (byte_index = 0; byte_index < decoder->interleave_size; byte_index++) {
                    *dest++ = *source++;
                    gathered++;
                }
                source += decoder->interleave_size * (decoder->channel_count - 1);
            } while (gathered < 0x100);
            if (decoder->sound_write_position + 0x100 == size) {
                set_flags(&staging->buf[0xF1], 3);
            }
            if (decoder->sound_write_position == 0) {
                set_flags(&block[1], 6);
                set_flags(&block[0x11], 2);
            }
            audio_decoder_send_block((u8 *)decoder, (s32)&audio_interleave_block_buffer[0], 0x100, (channel << 12) + decoder->sound_write_position);
        }
        decoder->sound_write_position = (decoder->sound_write_position + 0x100) % 0x1000;
        decoder->buffered_bytes -= decoder->channel_count << 8;
        decoder->sent_bytes += 0x100;
        pending = pending_after;
    }
}
