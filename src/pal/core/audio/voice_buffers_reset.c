#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern void *libc_memset(void *, s32, u32);
extern void voice_playback_queues_reset(void);
extern s32 voice_player_sounds[10];
extern u8 D_0021B350[6][320];
extern u8 voice_player_playback_buffers[16][0x780];
extern s32 voice_decode_blocks_remaining;
extern s32 voice_playback_transfer_result;

s32 D_0021E0E0 = 0;
s32 voice_playback_chunk_remaining = 0x780;
s32 D_0021E104 = 0;
s32 voice_playback_fill_index = 0;
s32 voice_capture_chunk_remaining = 0x140;
s32 voice_capture_read_index = 0;
s32 voice_capture_write_index = 0;

/* Resets the voice chat buffers: forgets every player's playing sound, clears the decode buffer
   and the playback ring and rewinds all the positions. */
void voice_buffers_reset(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        voice_player_sounds[i] = -1;
    }
    voice_playback_queues_reset();
    libc_memset(D_0021B350, 0, sizeof(D_0021B350));
    voice_decode_blocks_remaining = 6;
    voice_capture_read_index = 0;
    voice_capture_write_index = 0;
    D_0021E104 = 0;
    voice_playback_fill_index = 0;
    for (i = 0; i < 16; i++) {
        libc_memset(voice_player_playback_buffers[i], 0, sizeof(voice_player_playback_buffers[i]));
    }
    voice_capture_chunk_remaining = 0x140;
    voice_playback_chunk_remaining = 0x780;
    D_0021E0E0 = 0;
    voice_playback_transfer_result = 0;
}
