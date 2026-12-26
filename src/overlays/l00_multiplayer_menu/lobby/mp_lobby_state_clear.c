#include "common.h"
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
} Slot;

extern u8 mp_lobby_status_text_l00[];
extern s32 mp_lobby_slot_values_l00[5];
u8 mp_lobby_invite_queued_l00 = 0;
s32 mp_lobby_id_l00 = 0xffffffff;
s32 mp_lobby_channel_id_l00 = 0xffffffff;
s32 mp_lobby_destination_channel_l00 = 0xffffffff;
s32 mp_lobby_destination_game_l00 = 0xffffffff;
u8 mp_lobby_join_reply_pending_l00 = 0;
u8 mp_lobby_join_accepted_l00 = 0;
s32 mp_lobby_destination_kind_l00 = 0;
u8 mp_lobby_destination_locked_l00 = 0;
extern u8 mp_lobby_destination_password_l00;
s32 mp_lobby_reply_tries_l00 = 4;
extern Slot mp_lobby_slots_l00[5];
extern void mp_lobby_slots_save(void);

/* Frees one entry of the window. */
static __inline__ void clear_slot(Slot *slot) {
    slot->player_id = -1;
    slot->has_headset = 0;
    slot->local_players = 0;
    slot->fC = -1;
    slot->f10 = 0;
    slot->f20 = 0;
    slot->last_send_time = -1;
    slot->tries_left = mp_lobby_reply_tries_l00;
}

/* Clears the state of the chat window: no text, no line chosen and all five entries free. */
void mp_lobby_state_clear(void) {
    Slot *slots;
    s32 i;

    mp_lobby_status_text_l00[0] = 0;
    mp_lobby_invite_queued_l00 = 0;
    for (i = 0; i < 5; i++) {
        mp_lobby_slot_values_l00[i] = -1;
    }
    mp_lobby_channel_id_l00 = -1;
    mp_lobby_destination_channel_l00 = -1;
    mp_lobby_destination_game_l00 = -1;
    mp_lobby_id_l00 = -1;
    mp_lobby_join_reply_pending_l00 = 0;
    mp_lobby_join_accepted_l00 = 0;
    mp_lobby_destination_kind_l00 = 0;
    mp_lobby_destination_locked_l00 = 0;
    mp_lobby_destination_password_l00 = 0;
    slots = mp_lobby_slots_l00;
    for (i = 0; i < 5; i++) {
        clear_slot(&slots[i]);
    }
    mp_lobby_slots_save();
}
