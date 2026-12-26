/* cflags: */
/* C from the PAL source 0045E478.c) (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "pal/record_001F1480.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern Type001F1480 message_records[];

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
extern s32 current_level;
extern VoiceStreamPlayer D_002214D0;
extern s32 message_voice_stream_handle;
extern MessageEntry *message_table;
s32 message_voice_last_play_frame = 0;
extern s32 D_00221534;

extern s32 voice_stream_get_state(VoiceStreamPlayer *q, s32 a, void *buf);
extern s32 voice_stream_play(VoiceStreamPlayer *q, s32 a, s32 b, s32 c, s32 d);
extern s32 message_index_find(s32 a);

/* Plays a message's voice right away, if none is playing, more than 60 ticks passed since the
   last one and it was never shown. Returns 1 when it started, and counts it in the record. */
s32 message_voice_play_once(s16 id, s16 record) {
    u8 buf[4];
    Type001F1480 *entry;
    s32 sound;
    s32 handle;
    u32 now;

    if (voice_stream_free_count > 0) {
        if (voice_stream_get_state(&D_002214D0, message_voice_stream_handle, buf) != 0) {
            return 0;
        }
        if (D_00221534 - message_voice_last_play_frame < 0x3D) {
            return 0;
        }
        entry = &message_records[record];
        if (entry->f0 != 0) {
            return 0;
        }
        sound = message_table[message_index_find(id)].sound & 0x7FFF;
        handle = voice_stream_play(&D_002214D0, sound, 2, 0, message_table[message_index_find(id)].sound >> 15);
        message_voice_stream_handle = handle;
        if (voice_stream_get_state(&D_002214D0, handle, buf) != 0) {
            message_voice_last_play_frame = D_00221534;
            if (record >= 0) {
                if (entry->f0 < 0xFFFF) {
                    entry->f0 = entry->f0 + 1;
                }
                now = play_time_frames;
                if (entry->f4 < now) {
                    entry->f4 = now;
                }
                entry->f8 = entry->f8 | (1 << ((current_level - 1) % 20)) | 0x80000000;
            }
            return 1;
        }
    }
    return 0;
}
