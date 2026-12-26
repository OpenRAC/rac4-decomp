#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Request {
    s32 word_00, word_04, word_08;
    char text_0c[15];
    char text_1b[384];
    struct Request *next_19c;
} Request;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 pad0C[4];
    char name[0x18];
    s32 f28;
} LobbyReply;

typedef struct {
    u8 pad0[8];
    s32 f8;
    char name[15];
    u8 text[1];
} LobbyMessage;

extern char *libc_strcpy(char *, char *);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 libc_sscanf(void *p, const char *fmt,...);
extern s32 mp_message_send(Request *request);
extern void mp_lobby_refresh_deadline_start(void);
extern s32 mp_lobby_count_players(void);
extern void mp_lobby_send_state(s32);
extern void mp_lobby_host_time_stamp(void);

extern char mp_lobby_id_format[];
extern char mp_lobby_channel_id_format[];
extern char mp_lobby_join_locked_game_format[];
extern char mp_lobby_destination_format[];
extern s32 mp_session;
extern char mp_lobby_destination_password;
extern LobbyReply mp_lobby_slots[];
extern s32 mp_lobby_message_types[];
s32 mp_lobby_id __attribute__((weak)) = 0;
s32 mp_lobby_destination_kind __attribute__((weak)) = 0;
s32 mp_lobby_channel_id __attribute__((weak)) = 0;
s32 mp_lobby_destination_channel __attribute__((weak)) = 0;
s32 mp_lobby_destination_game __attribute__((weak)) = 0;
u8 mp_lobby_destination_locked __attribute__((weak)) = 0;

/* Returns whether the first id is valid and equal to the second. */
static __inline__ u8 func_L00_0070D8F8_equal(s32 first_id, s32 second_id)
{
    u8 result;

    return result = first_id != -1 && first_id == second_id;
}

/* Handles a join request: checks that we lead the lobby and the id matches, replies with accept
   (and the current destination), full or a refusal, and on success fills a slot and sends the
   lobby state. */
s32 mp_lobby_on_join_request(s32 event, LobbyMessage *msg)
{
    Request request;
    s32 lobby_id;
    s32 result = 2;
    s32 *player = *(s32 **)((u8 *)mp_session + 0x34);
    s32 slot;
    s32 local_players;
    s32 i;

    mp_lobby_host_time_stamp();
    if (event == 0) {
        result = 1;
    } else {
        request.word_08 = msg->f8;
        request.word_04 = 1;
        request.word_00 = mp_lobby_message_types[11];
        libc_strcpy(request.text_1b, (char *)(player + 1));
        slot = -1;
        local_players = 1;
        if (~mp_lobby_slots[0].f0 != 0
            && func_L00_0070D8F8_equal(**(s32 **)((u8 *)mp_session + 0x34), mp_lobby_slots[0].f0)
            && libc_sscanf(msg->text, mp_lobby_id_format, &lobby_id) == 1
            && lobby_id == mp_lobby_id) {
            if (msg->text[8] == '2') {
                local_players = 2;
            }
            if (mp_lobby_count_players() + local_players < 6) {
                for (i = 0; i < 5; i++) {
                    if (mp_lobby_slots[i].f0 == -1) {
                        slot = i;
                    } else if (mp_lobby_slots[i].f0 == msg->f8) {
                        slot = -1;
                    }
                }
            }
            if (slot == -1) {
                request.word_00 = mp_lobby_message_types[12];
                libc_strcpy(request.text_1b, (char *)(player + 1));
            } else if (mp_lobby_slots[slot].f0 == -1) {
                mp_lobby_refresh_deadline_start();
                request.word_00 = mp_lobby_message_types[10];
                if (mp_lobby_destination_kind == 1) {
                    libc_sprintf((s8 *)request.text_1b, (s8 *)mp_lobby_channel_id_format, mp_lobby_channel_id);
                } else if (mp_lobby_destination_kind == 2) {
                    if (mp_lobby_destination_locked != 0) {
                        libc_sprintf((s8 *)request.text_1b, (s8 *)mp_lobby_join_locked_game_format, mp_lobby_destination_channel, mp_lobby_destination_game, &mp_lobby_destination_password);
                    } else {
                        libc_sprintf((s8 *)request.text_1b, (s8 *)mp_lobby_destination_format, mp_lobby_destination_channel, mp_lobby_destination_game);
                    }
                }
            }
        }
        if (mp_message_send(&request) != 0 && slot != -1 && mp_lobby_slots[slot].f0 == -1) {
            mp_lobby_slots[slot].f0 = msg->f8;
            libc_strcpy(mp_lobby_slots[slot].name, msg->name);
            mp_lobby_slots[slot].f8 = local_players;
            mp_lobby_slots[slot].f28 = 4;
            mp_lobby_send_state(msg->f8);
        }
    }
    return result;
}
