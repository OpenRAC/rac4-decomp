/* cflags: -fmove-all-movables */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct PlayerSlot {
    s32 id;
    u8 pad4[0x28];
} PlayerSlot;

typedef struct Member {
    u8 pad0[0x1C];
    s32 id;
} Member;

typedef struct MemberList {
    s32 f0;
    s32 count;
    Member **members;
} MemberList;

typedef struct Room {
    u8 pad0[0x3D0];
    u8 open;
    u8 pad3D1[3];
    s32 current;
    u8 pad3D8[0x10];
    MemberList lists[1];
} Room;

typedef struct Session {
    u8 pad0[0x3C];
    Room *room;
} Session;

s32 mp_lobby_destination_kind = 0;
s32 mp_lobby_destination_channel = 0xffffffff;
s32 mp_lobby_destination_game = 0xffffffff;
u8 mp_lobby_destination_locked = 0;
extern s32 mp_clan_challenge_accepted_game_id;
extern s32 mp_clan_challenge_accepted_world_id;
extern Session *mp_session;
extern char mp_lobby_destination_password;
extern PlayerSlot mp_lobby_slots[];
extern char *libc_strcpy(char *, const char *);
extern void mp_lobby_kick_player(s32);
extern void mp_lobby_send_game_destination(s32, s32, s32, s32, const char *);

static __inline__ u8 is_member(s32 id) {
    Room *room = mp_session->room;
    MemberList *list;
    s32 found = 0;
    s32 i;

    if (room != NULL) {
        list = NULL;
        if (room->open != 0 && room->current >= 0) {
            list = &room->lists[room->current];
        }
        if (list != NULL) {
            for (i = 0; i < list->count; i++) {
                if (list->members[i]->id == id) {
                    found = 1;
                    break;
                }
            }
        }
    }
    return found;
}

/* Records a game destination and passes it to every occupied slot after the first, first
   removing members who are not in the clan list when the destination is the accepted clan
   challenge. Returns 1. */
s32 mp_lobby_set_game_destination(s32 channel_id, s32 game_id, s32 locked, const char *password) {
    s32 i;

    mp_lobby_destination_kind = 2;
    mp_lobby_destination_channel = channel_id;
    mp_lobby_destination_game = game_id;
    mp_lobby_destination_locked = locked;
    if (locked != 0) {
        libc_strcpy(&mp_lobby_destination_password, password);
    } else {
        mp_lobby_destination_password = 0;
    }
    for (i = 1; i < 5; i++) {
        s32 id = mp_lobby_slots[i].id;

        if (id == -1) {
            continue;
        }
        if (channel_id == mp_clan_challenge_accepted_world_id && game_id == mp_clan_challenge_accepted_game_id && mp_session->room != NULL && !is_member(id)) {
            mp_lobby_kick_player(id);
        }
        mp_lobby_send_game_destination(id, channel_id, game_id, locked, password);
    }
    return 1;
}
