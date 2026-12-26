#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    u8 f4;
    s32 f8;
    s32 fC;
    u8 f10;
    u8 pad11[0xF];
    s32 f20;
    s32 f24;
    s32 f28;
} LobbySlot;

typedef struct {
    char s[0x16];
} Name;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0xF];
    Name f1B;
    char pad[0x185 - 0x16];
} LobbyMessage;

extern s32 mp_message_send(void *);

extern LobbySlot mp_lobby_slots[];
extern s32 mp_lobby_message_types[];
extern Name str_quick_it_s_the_cops;
extern u8 mp_lobby_status_text[];
extern s32 mp_lobby_slot_values[];
extern u8 mp_lobby_destination_password;
s32 mp_lobby_reply_tries[1] = {4};
u8 mp_lobby_invite_queued = 0;
s32 mp_lobby_id = -1;
u8 mp_lobby_join_reply_pending = 0;
u8 mp_lobby_join_accepted = 0;
s32 mp_lobby_destination_kind = 0;
s32 mp_lobby_channel_id = -1;
s32 mp_lobby_destination_channel = -1;
s32 mp_lobby_destination_game = -1;
u8 mp_lobby_destination_locked = 0;

static __inline__ void reset_slot(LobbySlot *p) {
    p->f0 = -1;
    p->f4 = 0;
    p->f8 = 0;
    p->fC = -1;
    p->f10 = 0;
    p->f20 = 0;
    p->f24 = -1;
    p->f28 = mp_lobby_reply_tries[0];
}

static __inline__ void reset_state(void) {
    s32 i;
    s32 none;

    reset_slot(&mp_lobby_slots[0]);
    none = -1;
    mp_lobby_status_text[0] = 0;
    mp_lobby_invite_queued = 0;
    for (i = 4; i >= 0; i--) {
        mp_lobby_slot_values[i] = none;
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

/* Sends each other member a disband message and resets the lobby state. Returns 0 if any send
   failed. */
s32 mp_lobby_disband(void) {
    LobbyMessage request;
    LobbySlot *p;
    s32 result = 1;
    s32 i;

    i = 1;
    do {
        p = &mp_lobby_slots[i];
        if (p->f0 != -1) {
            request.f0 = mp_lobby_message_types[7];
            request.f4 = 1;
            request.f8 = p->f0;
            request.f1B = str_quick_it_s_the_cops;
            if (mp_message_send(&request) != 0) {
                reset_slot(p);
            } else {
                result = 0;
            }
        }
        i++;
    } while (i < 5);

    reset_state();
    return result;
}
