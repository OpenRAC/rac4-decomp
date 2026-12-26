#include "common.h"
#include "pal/record_001F1480.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct MessageEntry {
    u8 pad0[0xC];
    u16 sound;
    u8 padE[2];
} MessageEntry;

typedef struct VoiceStreamPlayer {
    s32 x0;
} VoiceStreamPlayer;

extern s32 voice_stream_free_count;
extern u32 play_time_frames;
extern s32 D_0021E298__pal;
extern VoiceStreamPlayer D_00222648__pal;
extern s32 message_voice_stream_handle;
extern MessageEntry *D_00222464__pal;
s32 message_voice_last_play_frame = 0;
extern s32 D_002226C4__pal;

extern s32 voice_stream_get_state_pal(VoiceStreamPlayer *q, s32 a, void *buf);
extern s32 voice_stream_play_pal(VoiceStreamPlayer *q, s32 a, s32 b, s32 c, s32 d);
extern s32 message_index_find(s32 a);

// Queues a request for entry b of the table at `message_records` when the queue at D_00222648__pal is free, then updates that entry's counters.
s32 message_voice_play_once(s16 id, s16 record) {
    u8 buf[4];
    Type001F1480 *entry;
    s32 sound;
    s32 handle;
    u32 now;

    if (voice_stream_free_count > 0) {
        if (voice_stream_get_state_pal(&D_00222648__pal, message_voice_stream_handle, buf) != 0) {
            return 0;
        }
        if (D_002226C4__pal - message_voice_last_play_frame < 0x33) {
            return 0;
        }
        entry = &message_records[record];
        if (entry->f0 != 0) {
            return 0;
        }
        sound = D_00222464__pal[message_index_find(id)].sound & 0x7FFF;
        handle = voice_stream_play_pal(&D_00222648__pal, sound, 2, 0, D_00222464__pal[message_index_find(id)].sound >> 15);
        message_voice_stream_handle = handle;
        if (voice_stream_get_state_pal(&D_00222648__pal, handle, buf) != 0) {
            message_voice_last_play_frame = D_002226C4__pal;
            if (record >= 0) {
                if (entry->f0 < 0xFFFF) {
                    entry->f0 = entry->f0 + 1;
                }
                now = play_time_frames;
                if (entry->f4 < now) {
                    entry->f4 = now;
                }
                entry->f8 = entry->f8 | (1 << ((D_0021E298__pal - 1) % 20)) | 0x80000000;
            }
            return 1;
        }
    }
    return 0;
}
