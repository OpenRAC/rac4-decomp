#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 voice_headset_is_open(void);
extern s32 voice_playback_needs_data(void);
extern s32 headset_sync_request(s32, void *);
extern s32 voice_headset_transfer(s32 arg0, s32 arg1, s32 arg2);
extern char voice_player_playback_buffers_short[];
extern char voice_capture_block_ring_short[];
extern s32 D_21DBFC;
extern s32 D_0021E090;
s32 D_0021E058 = 0;
s32 voice_playback_queued_us = 0;
s32 D_0021E07C = 0;
s32 voice_playback_chunk_remaining = 0;
s32 voice_capture_chunk_remaining = 0;
s32 voice_capture_write_index = 0;

/* Services the headset: asks which direction is ready, hands it the next part of that ring and,
   for playback, adds the queued duration in microseconds to `voice_playback_queued_us`. */
void voice_headset_update(void) {
    char *buffer;
    s32 direction;
    s32 temp_v1;
    s32 temp_v0_2;
    s32 temp_v1_2;
    s32 temp_a3;
    s32 temp_a2;
    s32 temp_a0;
    s32 temp_a1;
    s32 var_a1;
    s32 size;
    s32 var_v1;
    s32 *temp_v1_3;

    if (voice_headset_is_open() == 0) {
        return;
    }
    if (headset_sync_request(1, &D_21DBFC) == 1) {
        return;
    }
    direction = voice_playback_needs_data();
    if (direction == -1) {
        return;
    }
    if (direction == 0) {
        temp_v1 = D_0021E058;
        D_0021E058 = 0;
        temp_v0_2 = voice_capture_chunk_remaining - temp_v1;
        voice_capture_chunk_remaining = temp_v0_2;
        if (temp_v0_2 == 0) {
            temp_v1_2 = voice_capture_write_index + 1;
            if (temp_v1_2 >= 0) {
                var_v1 = ((temp_v1_2 ^ 8) == 0) ? 0 : temp_v1_2;
            } else {
                var_v1 = 8;
            }
            voice_capture_write_index = var_v1;
            voice_capture_chunk_remaining = 0x140;
        }
        size = voice_capture_chunk_remaining;
        buffer = (voice_capture_write_index * 0x140) + voice_capture_block_ring_short;
    } else {
        temp_a3 = D_0021E07C;
        temp_v1_3 = &D_0021E058 + D_0021E090;
        temp_a2 = *temp_v1_3;
        *temp_v1_3 = 0;
        temp_a0 = voice_playback_chunk_remaining - temp_a2;
        buffer = (temp_a3 * 0x780) + voice_player_playback_buffers_short;
        voice_playback_chunk_remaining = temp_a0;
        if (temp_a0 == 0) {
            temp_a1 = temp_a3 + 1;
            if (temp_a1 >= 0) {
                var_a1 = ((temp_a1 ^ 0x10) == 0) ? 0 : temp_a1;
            } else {
                var_a1 = 0x10;
            }
            D_0021E07C = var_a1;
            voice_playback_chunk_remaining = 0x780;
        }
        size = voice_playback_chunk_remaining;
    }
    voice_headset_transfer(direction, (s32)buffer, size);
    if (direction == 1) {
        voice_playback_queued_us = voice_playback_queued_us + ((size / 320) * 0x4E20);
    }
}
