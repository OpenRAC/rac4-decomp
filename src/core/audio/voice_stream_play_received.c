#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 voice_headset_is_open(void);
extern s32 voice_playback_write(s32 arg0, s32 arg1);
extern s32 voice_roster_find_player(s32 arg0);
extern s32 voice_playback_queue_block(s32 arg0, void *arg1);
extern s32 voice_playback_find_free_queue(void);
extern s32 D_00172168[];
extern s32 voice_send_stream_short[];
extern s32 voice_player_sounds_short[];
extern s32 voice_player_muted_flags[];

typedef struct {
    s32 mode;
    s32 player_id;
    u8 *voice_bytes;
    u32 length;
    u32 consumed_length;
} VoicePlayRequest;

// Dispatches a data transfer request to either the slot-based channel processor or `voice_playback_write`.
void voice_stream_play_received(VoicePlayRequest *arg0) {
    s32 ok;
    s32 id;
    s32 slot;
    s32 tmp;
    s32 i;
    u32 off;
    u8 *buf;

    if (voice_headset_is_open() == 0) {
        arg0->consumed_length = arg0->length;
        return;
    }
    ok = 1;
    id = arg0->player_id;
    if (D_00172168[0] == 0) {
        id = voice_roster_find_player(id);
    }
    if (id == -1 || arg0 == 0 || arg0->length == 0) {
        return;
    }
    if (arg0->mode == ok) {
        off = 0;
        slot = -1;
        buf = arg0->voice_bytes;
        if (voice_player_muted_flags[id] != 0) {
            arg0->consumed_length = arg0->length;
            return;
        }
        if (voice_player_sounds_short[id] != -1) {
            slot = voice_player_sounds_short[id];
        } else {
            tmp = voice_playback_find_free_queue();
            if (tmp != -1) {
                for (i = 0; i < 10; i++) {
                    if (voice_player_sounds_short[i] == tmp) {
                        voice_player_sounds_short[i] = -1;
                    }
                }
                voice_player_sounds_short[id] = tmp;
                slot = tmp;
            } else {
                arg0->consumed_length = arg0->length;
                return;
            }
        }
        for (; off < arg0->length; off += 8) {
            voice_playback_queue_block(slot, buf + off);
        }
        arg0->consumed_length = off;
    } else {
        voice_send_stream_short[1] = ok;
        arg0->consumed_length = voice_playback_write((s32)arg0->voice_bytes, arg0->length);
        voice_send_stream_short[3] = id;
    }
}
