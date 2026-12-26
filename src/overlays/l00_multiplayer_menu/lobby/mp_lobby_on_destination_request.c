#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 player_id;
    u8 pad4[0x28];
} LobbySlot;

typedef struct {
    u8 pad0[8];
    s32 sender_id;
} NetMessage;

extern void mp_lobby_host_time_stamp(void);
extern void mp_lobby_send_channel_id(s32 arg0);
extern s32 mp_lobby_send_game_destination(s32 arg0, u32 arg1, u32 arg2, s32 arg3, const char *arg4);

extern LobbySlot mp_lobby_slots[];
extern s32 mp_session;
extern char mp_lobby_destination_password;
s32 mp_lobby_destination_kind = 0;
u32 mp_lobby_destination_channel = 0;
u32 mp_lobby_destination_game = 0;
u8 mp_lobby_destination_locked = 0;

/* Returns whether the first id is valid and equal to the second. */
static __inline__ u8 func_L00_0070E280_equal(s32 first_id, s32 second_id)
{
    u8 result;

    return result = first_id != -1 && first_id == second_id;
}

/* When we lead the lobby and the sender is in a slot, sends the current destination (channel or
   game) to that player again. */
s32 mp_lobby_on_destination_request(s32 event, NetMessage *message)
{
    s32 result = 1;
    s32 ok;
    s32 id;
    s32 cur;
    u8 same;
    s32 i;
    s32 sender_id;
    s64 found;
    s64 key;

    mp_lobby_host_time_stamp();
    if (event == 2) {
        id = mp_lobby_slots[0].player_id;
        ok = 0;
        if (id != -1) {
            ok = result;
        }
        if (ok != 0) {
            cur = **(s32 **)((u8 *)mp_session + 0x34);
            same = func_L00_0070E280_equal(cur, id);
            if (same != 0) {
                sender_id = message->sender_id;
                key = sender_id;
                i = 0;
                do {
                    found = mp_lobby_slots[i].player_id == key;
                    i++;
                } while (i < 5 && found == 0);
                if (found != 0) {
                    if (mp_lobby_destination_kind == 1) {
                        mp_lobby_send_channel_id(sender_id);
                    } else if (mp_lobby_destination_kind == 2) {
                        mp_lobby_send_game_destination(message->sender_id, mp_lobby_destination_channel, mp_lobby_destination_game, mp_lobby_destination_locked, &mp_lobby_destination_password);
                    }
                }
            }
        }
        result = 2;
    }
    return result;
}
