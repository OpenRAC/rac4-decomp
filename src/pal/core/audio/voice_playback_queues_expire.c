/* cflags: -G16 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

s32 voice_playback_draining[3] = {0};
extern u8 voice_playback_queued_blocks[];
extern u8 voice_playback_cooldowns[3];

typedef struct { u8 bytes[8]; } VoicePacket;

typedef struct {
    void *pcm;
    u16 sample_count;
    u8 f6[2];
    u8 *packet;
    u8 fC[2];
    u16 fE;
    u8 f10[8];
} DecodeSlot;

typedef struct {
    u8 f0[4];
    void *first_decoder;
    void *second_decoder;
    void *third_decoder;
    u8 f10[0x18];
    DecodeSlot slots[3];
} VoiceCodec;

extern s32 voice_vblank_count;
/* The two trailing slot words are also accessed by their own addresses. */
extern s32 voice_playback_draining_second;
extern s32 voice_playback_draining_third;
extern u8 voice_decode_block_buffers[3][0x800];
extern u8 voice_silence_reference_block[0x140];
extern char str_we_re_not_ready_for_a[];
extern char str_decoder_error[];
extern char str_multidecode_produced_a_zero_block_slap[];
extern char str_didn_t_decode_any_data_wonder[];
extern char str_multidecode_didn_t_produce_any_bytes[];
extern s32 voice_playback_has_audio(void);
extern s32 libc_printf(const char *, ...);
extern void *libc_memset(void *, s32, u32);
extern void *libc_memmove(void *, const void *, u32);
extern void *libc_memcpy(void *, const void *, u32);
extern s32 libc_memcmp(const void *, const void *, u32);
extern s32 voice_decoder_load_work_area(void *, void *, void *);
extern s32 voice_decode_mix(void *, void *, void *, const void *, const void *, const void *);
extern s32 voice_get_synth_byte(void *, u8 *);
extern void voice_decoder_save_work_area(void *, void *, void *);

/* Drain queued blocks from three slots and copy decoded samples to output. */
s32 voice_playback_decode(VoiceCodec *context, u8 *output)
{
    s32 length = 0;
    s32 i;
    u8 done;

    if (!voice_playback_has_audio()) {
        libc_printf(str_we_re_not_ready_for_a, voice_vblank_count);
        return 0;
    }
    for (i = 0; i < 3; i++) {
        u8 pending = voice_playback_queued_blocks[i];

        if (pending >= 4 || voice_playback_draining[i] == 1) {
            if (pending == 0) {
                libc_memset(context->slots[i].packet, 0, 8);
            } else {
                voice_playback_draining[i] = 1;
                *(u8 *)((u32)i + (u32)voice_playback_cooldowns) = 4;
                *(VoicePacket *)context->slots[i].packet = *(VoicePacket *)voice_decode_block_buffers[i];
                --voice_playback_queued_blocks[i];
                libc_memmove(voice_decode_block_buffers[i], voice_decode_block_buffers[i] + 8, 0x7F8);
            }
        } else {
            libc_memset(context->slots[i].packet, 0, 8);
        }
    }
    if (voice_playback_draining[0] == 0 && voice_playback_draining_second == 0 && voice_playback_draining_third == 0) {
        return 0;
    }
    voice_decoder_load_work_area(context->first_decoder, context->second_decoder, context->third_decoder);
    context->slots[0].fE = 0;
    context->slots[1].fE = 0;
    context->slots[2].fE = 0;
    do {
        s32 result = voice_decode_mix(context->first_decoder, context->second_decoder, context->third_decoder,
                                   &context->slots[0], &context->slots[1], &context->slots[2]);
        if (result != 0) {
            libc_printf(str_decoder_error, voice_vblank_count, result);
            return 0;
        }
        if (context->slots[0].sample_count != 0) {
            libc_memset(voice_silence_reference_block, 0, 0x140);
            if (libc_memcmp(context->slots[0].pcm, voice_silence_reference_block, 0x140) == 0) {
                libc_printf(str_multidecode_produced_a_zero_block_slap, voice_vblank_count, voice_playback_queued_blocks[0]);
            }
            libc_memcpy(output + length, context->slots[0].pcm, context->slots[0].sample_count * 2);
            length += context->slots[0].sample_count * 2;
        } else {
            libc_printf(str_didn_t_decode_any_data_wonder, voice_vblank_count);
        }
        voice_get_synth_byte(context->first_decoder, &done);
    } while (done == 0);
    voice_decoder_save_work_area(context->first_decoder, context->second_decoder, context->third_decoder);
    if (length == 0) {
        libc_printf(str_multidecode_didn_t_produce_any_bytes, voice_vblank_count);
    }
    return length;
}

/* A slot is available when it is unblocked and any active cooldown has expired. */
s32 voice_playback_queue_is_free(s32 slot)
{
    if (voice_playback_draining[slot] == 1) {
        if (voice_playback_queued_blocks[slot] == 0 && voice_playback_cooldowns[slot] == 0) {
            return 1;
        }
        return 0;
    }
    if (voice_playback_queued_blocks[slot] == 0) {
        return 1;
    }
    return 0;
}

/* Clear expired slots and decrement the cooldown for unblocked slots. */
void voice_playback_queues_expire(void)
{
    u8 *blocked = voice_playback_queued_blocks;
    s32 slot;
    for (slot = 0; slot < 3; slot++) {
        if (voice_playback_draining[slot] == 1 && *(u8 *)((u32)slot + (u32)blocked) == 0) {
            if (voice_playback_cooldowns[slot] == 0) {
                voice_playback_draining[slot] = 0;
            } else {
                voice_playback_cooldowns[slot]--;
            }
        }
    }
}
