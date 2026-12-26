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
    s32 message_type;
    s32 f4;
    s32 target_id;
    char fC[0xF];
    char body[0x185];
} NetMessage;

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 mp_message_send(void *);
extern void mp_lobby_refresh_deadline_start(void);

extern char mp_lobby_id_format[];
extern LobbySlot mp_lobby_slots[];
extern s32 mp_lobby_kick_message_type[];
s32 mp_lobby_id = 0;
s32 mp_lobby_reply_tries[1] = {4};

static __inline__ void reset_slot(LobbySlot *p) {
    p->player_id = -1;
    p->has_headset = 0;
    p->local_players = 0;
    p->fC = -1;
    p->f10 = 0;
    p->f20 = 0;
    p->last_send_time = -1;
    p->tries_left = mp_lobby_reply_tries[0];
}

/* Removes a player from the lobby: sends them the removal message carrying the lobby id and
   empties their slot. */
s32 mp_lobby_kick_player(s32 player_id) {
    NetMessage request;
    s32 i;
    s32 result = 0;
    s32 none;

    for (i = 0; i < 5; i++) {
        if (player_id == mp_lobby_slots[i].player_id) {
            break;
        }
    }
    none = -1;
    i = i == 5 ? none : i;
    if (i != none) {
        request.message_type = mp_lobby_kick_message_type[0];
        request.f4 = 1;
        request.target_id = player_id;
        libc_sprintf(request.body, mp_lobby_id_format, mp_lobby_id);
        result = mp_message_send(&request);

        reset_slot(&mp_lobby_slots[i]);
        mp_lobby_refresh_deadline_start();
    }
    return result;
}
