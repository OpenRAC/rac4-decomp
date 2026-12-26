#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xFA];
    u8 slot_teams[0xA];
    u8 slot_player_ids[0xA];
} MatchRoster;

typedef struct {
    u8 pad0[0x8];
    s32 connection;
    s32 fallback_connection;
    s32 player_id;
    u8 pad14[0x2C - 0x14];
    s32 team;
} VoiceSessionIds;

typedef struct {
    u8 pad0[0x14];
    s32 channel;
} VoiceSendState;

extern VoiceSessionIds online_session_state;
extern MatchRoster *match_setup;
extern VoiceSendState voice_send_stream_short;
extern s32 dme_configure_voice(s32 arg0, s32 arg1);

/* Selects who hears the local player: a non-zero argument sends voice to everyone (channel 0),
   zero to the player's team only. Updates the team from the session first. */
void voice_set_team_channel(s32 to_everyone) {
    s32 connection;
    s32 i;

    connection = online_session_state.connection;
    if (connection == 0) {
        connection = online_session_state.fallback_connection;
        if (connection == 0) {
            return;
        }
    }
    if (match_setup == 0) {
        return;
    }
    for (i = 0; i < 0xA; i++) {
        if (match_setup->slot_player_ids[i] == online_session_state.player_id) {
            online_session_state.team = match_setup->slot_teams[i];
            break;
        }
    }
    if (to_everyone != 0) {
        if (voice_send_stream_short.channel != 0) {
            voice_send_stream_short.channel = 0;
            dme_configure_voice(connection, 0);
        }
    } else {
        if (voice_send_stream_short.channel == 0) {
            voice_send_stream_short.channel = online_session_state.team + 1;
            dme_configure_voice(connection, voice_send_stream_short.channel);
        }
    }
}
