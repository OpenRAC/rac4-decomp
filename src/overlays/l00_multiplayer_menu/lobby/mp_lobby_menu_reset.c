#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 account_id;
    u8 f4;
    s32 f8;
    s32 fC;
    u8 f10;
    u8 pad11[0xF];
    s32 f20;
    s32 f24;
    s32 f28;
} LobbySlot;

u8 D_00220B08 __attribute__((weak)) = 0;
u8 mp_lobby_update_running __attribute__((weak)) = 0;
u8 mp_lobby_invite_queued __attribute__((weak)) = 0;
s32 mp_lobby_id __attribute__((weak)) = 0;
u8 mp_lobby_join_reply_pending __attribute__((weak)) = 0;
u8 mp_lobby_join_accepted __attribute__((weak)) = 0;
s32 mp_lobby_destination_kind __attribute__((weak)) = 0;
s32 mp_lobby_channel_id __attribute__((weak)) = -1;
s32 mp_lobby_destination_channel __attribute__((weak)) = -1;
s32 mp_lobby_destination_game __attribute__((weak)) = -1;
u8 mp_lobby_destination_locked __attribute__((weak)) = 0;
s32 mp_lobby_reply_tries __attribute__((weak)) = 0;
extern u8 mp_lobby_status_text_l00[];
extern s32 mp_lobby_slot_values_l00[5];
extern s32 mp_lobby_message_types_l00[15];
extern s32 mp_lobby_message_handlers[15];
extern char mp_lobby_destination_password[8];
extern LobbySlot mp_lobby_slots[5];
extern s32 mp_message_type_register(s32, s32, s32);
extern void mp_message_type_allow_mode(s32, s32);
extern void voice_roster_set(s32, s32 *);

static __inline__ void clearSlot(LobbySlot *p) {
        p->account_id = -1;
        p->f4 = 0;
        p->f8 = 0;
        p->fC = -1;
        p->f10 = 0;
        p->f20 = 0;
        p->f24 = -1;
        p->f28 = mp_lobby_reply_tries;
}

/* Resets the lobby menu: clears the destination and slot state, registers the 15 lobby message
   types for both modes and empties the five slots. */
/* Resets the lobby menu state, registers its entries and clears the player slots. */
void mp_lobby_menu_reset(void)
{
    s32 i;
    s32 j;
    s32 slot;

    D_00220B08 = 1;
    mp_lobby_status_text_l00[0] = 0;
    mp_lobby_update_running = 0;
    mp_lobby_invite_queued = 0;
    {
        s32 v = -1;
        for (j = 4; j >= 0; j--)
            mp_lobby_slot_values_l00[j] = v;
    }
    mp_lobby_join_reply_pending = 0;
    mp_lobby_join_accepted = 0;
    mp_lobby_destination_kind = 0;
    mp_lobby_channel_id = -1;
    mp_lobby_destination_channel = -1;
    mp_lobby_destination_game = -1;
    mp_lobby_destination_locked = 0;
    mp_lobby_id = -1;
    mp_lobby_destination_password[0] = 0;
    for (i = 0; i < 15; i++) {
        s32 value = mp_message_type_register(mp_lobby_message_handlers[i], 0, 0);
        s32 *row = &mp_lobby_message_types_l00[i];

        *row = value;
        for (slot = 0; slot < 2; slot++) {
            mp_message_type_allow_mode(mp_lobby_message_types_l00[i], slot);
        }
    }
    for (j = 0; j < 5; j++) {
        clearSlot(&mp_lobby_slots[j]);
    }
    voice_roster_set(5, mp_lobby_slot_values_l00);
}
