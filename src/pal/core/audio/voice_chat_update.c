#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 state;
    u8 pad4[4];
    s32 primary;
    s32 secondary;
    s32 local;
    u8 pad14[0x225 - 0x14];
    u8 flush;
    u8 pad226[0x250 - 0x226];
    u8 host;
    s32 slot;
    s32 offline;
    u8 pad25C[0x7F8 - 0x25C];
    u8 kind;
} Profile;

typedef struct {
    s32 state;
    s32 active;
    s32 id;
    s32 arg;
    s32 ticks;
    s32 channel;
} Stream;

typedef struct {
    u8 pad[0x104];
    u8 peers[10];
    u8 rest[0x1AC - 0x10E];
    u16 mask;
} Peers;

extern Profile online_session_state;
extern Stream voice_send_stream;
extern s32 voice_player_sounds[];
extern u8 D_0021DC80[];
extern s32 net_voice_status_message_type;
extern Peers *match_setup;
extern s32 target_frame_rate;
extern s32 voice_vblank_count;
extern s32 voice_playback_queued_us;
extern u8 D_0021B350[6][320];

s32 voice_chat_update_count = 0;
s32 voice_local_is_talking = 0;
s32 voice_decode_blocks_remaining = 6;
void *voice_codec = NULL;
s32 voice_roster_count = 0;
s32 *voice_roster_ids = NULL;
s32 voice_capture_started = 0;
s32 voice_send_start_time = 0;
s32 D_0021E150 = 0;
u8 voice_was_ready_to_send = 0;
s32 voice_last_playback_vblank = -1;
extern s32 voice_dme_status;

extern s32 voice_headset_poll_connection(void);
extern s32 voice_capture_start(s32 *);
extern s32 voice_headset_is_open(void);
extern s32 voice_roster_find_player(s32);
extern s32 voice_playback_has_audio(void);
extern s32 voice_playback_decode(void *, u8 *);
extern s32 voice_playback_next_block(void);
extern void voice_playback_queues_expire(void);
extern s32 voice_playback_queue_is_free(s32);
extern void voice_headset_update(void);
extern s32 dme_get_stream(s32, s32, s32);
extern s32 dme_get_voice_status(s32, s32);
extern s32 dme_stop_stream(s32, s32);
extern s32 dme_my_index(s32, s32);
extern s32 dme_get_local_time(s32 *);
extern s32 dme_send_app(s32, s32, s32, s32, s32, void *);

/* Per-frame voice chat update: starts or stops transmission depending on whether anyone else can
   hear, decodes received speech into the playback ring, services the headset and about every 60
   ticks reports whether the headset is open. */
void voice_chat_update(void)
{
    s32 id;
    s32 message;
    s32 status;
    s32 connection;
    s32 primary = 1;
    s32 idx;
    s32 i;
    s32 ready;
    s32 changed;
    s32 recent;
    u8 available;
    u8 *block;
    void *destination;

    connection = online_session_state.primary;
    if (!connection) {
        connection = online_session_state.secondary;
        primary = 0;
        if (!connection)
            return;
    }
    voice_chat_update_count++;
    voice_send_stream.active = 0;
    voice_headset_poll_connection();
    dme_get_stream(connection, voice_send_stream.channel, (s32)D_0021DC80);
    dme_get_voice_status(connection, (s32)&voice_dme_status);
    if (!voice_capture_started)
        voice_capture_start(&voice_capture_started);
    if (primary) {
        s32 found;
        s32 i;
        Peers *peers = match_setup;
        found = 0;
        for (i = 0; !found && i < 10; i++) {
            if (peers && peers->peers[i] != 255 && peers->peers[i] != online_session_state.local)
                found = 1;
        }
        if (!found)
            voice_local_is_talking = 0;
    } else {
        s32 found;
        s32 i;
        dme_my_index((s32)&id, online_session_state.secondary);
        id = voice_roster_find_player(id);
        found = 0;
        for (i = 0; !found && i < voice_roster_count; i++) {
            if (voice_roster_ids[i] != -1 && voice_roster_ids[i] != id)
                found = 1;
        }
        if (!found)
            voice_local_is_talking = 0;
    }
    if (voice_local_is_talking && voice_capture_started && voice_headset_is_open())
        ready = 1;
    else
        ready = 0;
    if (!voice_was_ready_to_send) {
        if (ready) {
            if (!voice_send_stream.state && voice_dme_status == 1 && voice_headset_is_open())
                voice_send_stream.state = 2;
        } else {
            goto reset;
        }
    } else if (ready) {
        if (voice_capture_started == 1 && voice_send_stream.state == 2) {
            dme_get_local_time(&voice_send_start_time);
            voice_send_stream.state = 1;
        }
    } else if (voice_send_stream.state == 1) {
        dme_stop_stream(connection, voice_send_stream.id);
        voice_send_stream.ticks = 0;
        voice_send_stream.state = 0;
        voice_send_start_time = 0;
    } else if (voice_send_stream.state == 2) {
        voice_send_stream.ticks = 0;
        voice_send_stream.state = 0;
        voice_send_start_time = 0;
    }
    goto update;
reset:
    if (voice_send_stream.state) {
        voice_send_stream.ticks = 0;
        voice_send_stream.state = 0;
        voice_send_start_time = 0;
    }
update:
    dme_get_local_time(&D_0021E150);
    if (voice_chat_update_count % 30 == 0 && voice_send_stream.state == 1)
        voice_send_stream.ticks++;
    voice_was_ready_to_send = ready;
    if (voice_last_playback_vblank != voice_vblank_count || target_frame_rate == 30)
        changed = 1;
    else
        changed = 0;
    recent = voice_playback_queued_us < 120000;
    available = voice_playback_has_audio();
    if (changed && recent && available) {
        block = D_0021B350[6 - voice_decode_blocks_remaining];
        voice_last_playback_vblank = voice_vblank_count;
        idx = 1;
        do {
            --idx;
            voice_playback_decode(voice_codec, block);
            if (--voice_decode_blocks_remaining == 0)
                goto complete;
        } while (idx);
        goto flush;
complete:
        {
            destination = (void *)voice_playback_next_block();
            if (destination) {
                __builtin_memcpy(destination, D_0021B350, sizeof(D_0021B350));
                voice_decode_blocks_remaining = 6;
            }
        }
flush:
        online_session_state.flush = 1;
    }
    voice_playback_queues_expire();
    for (i = 0; i < 10; i++) {
        if (voice_player_sounds[i] != -1 && voice_playback_queue_is_free(voice_player_sounds[i]) == 1)
            voice_player_sounds[i] = -1;
    }
    voice_headset_update();
    if (primary && voice_vblank_count % 60 == 0) {
        status = voice_headset_is_open();
        if (online_session_state.host) {
            Peers *peers = match_setup;
            if (peers) {
                s32 mask = 1 << online_session_state.slot;
                if (status)
                    peers->mask |= mask;
                else
                    peers->mask &= ~mask;
            }
        } else if (online_session_state.state >= 10) {
            message = status;
            if (online_session_state.offline)
                return;
            dme_send_app(online_session_state.kind | 0x50, connection, online_session_state.slot, net_voice_status_message_type, 4, &message);
        }
    }
}
