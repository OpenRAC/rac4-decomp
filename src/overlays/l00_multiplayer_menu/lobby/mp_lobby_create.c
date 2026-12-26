#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 player_id;
    u8 has_headset;
    s32 local_players;
    s32 fC;
    u8 f10;
    u8 pad11[0xF];
    s32 f20;
    s32 last_send_time;
    s32 tries_left;
} LobbySlot;

typedef struct {
    u8 pad0[0x34];
    s32 *local_player;
} MpSession;

extern s32 voice_headset_is_open(void);
extern s32 timer_get_ticks(void);
extern s64 func_0012FEB0(s32, s64);
extern s32 mp_lobby_move_to_new_channel(void);

extern MpSession *mp_session;
extern s32 D_00172174[];
extern u8 mp_lobby_destination_password;
extern LobbySlot mp_lobby_slots[];
extern u8 mp_lobby_status_text[];
extern s32 mp_lobby_slot_values[];

s32 mp_lobby_reply_tries = 4;
u8 mp_lobby_invite_queued = 0;
s32 mp_lobby_id = -1;
u8 mp_lobby_join_reply_pending = 0;
u8 mp_lobby_join_accepted = 0;
s32 mp_lobby_destination_kind = 0;
s32 mp_lobby_channel_id = -1;
s32 mp_lobby_destination_channel = -1;
s32 mp_lobby_destination_game = -1;
u8 mp_lobby_destination_locked = 0;

static __inline__ void clear_slot(LobbySlot *slot) {
    slot->player_id = -1;
    slot->has_headset = 0;
    slot->local_players = 0;
    slot->fC = -1;
    slot->f10 = 0;
    slot->f20 = 0;
    slot->last_send_time = -1;
    slot->tries_left = mp_lobby_reply_tries;
}

/* Makes this player the first lobby slot, empties the other four, stamps a new lobby id and
   opens the chat channel; on failure it resets the lobby state. Returns the channel result. */
s32 mp_lobby_create(void) {
    s32 i;
    s32 result;

    mp_lobby_slots[0].player_id = *mp_session->local_player;
    mp_lobby_slots[0].has_headset = voice_headset_is_open() != 0;
    mp_lobby_slots[0].local_players = D_00172174[0];
    for (i = 1; i < 5; i++) {
        clear_slot(&mp_lobby_slots[i]);
    }
    mp_lobby_id = -1;
    do {
        mp_lobby_id = func_0012FEB0(timer_get_ticks(), 0x24000);
    } while (mp_lobby_id == -1);
    result = mp_lobby_move_to_new_channel();
    if (result == 0) {
        clear_slot(&mp_lobby_slots[0]);
        mp_lobby_status_text[0] = 0;
        mp_lobby_invite_queued = 0;
        for (i = 4; i >= 0; i--) {
            mp_lobby_slot_values[i] = -1;
        }
        mp_lobby_join_reply_pending = 0;
        mp_lobby_join_accepted = 0;
        mp_lobby_destination_kind = 0;
        mp_lobby_channel_id = -1;
        mp_lobby_destination_channel = -1;
        mp_lobby_destination_game = -1;
        mp_lobby_id = -1;
        mp_lobby_destination_locked = 0;
        mp_lobby_destination_password = 0;
    }
    return result;
}
