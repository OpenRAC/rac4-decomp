#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void mp_message_send();
extern char mp_lobby_game_password_format[];
extern char mp_lobby_game_destination_format[];
extern s32 mp_lobby_game_destination_message_type[];

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0xF];
    char f1B[0x185];
} LobbyMessage;

/* Sends a player the game destination: two ids and a password, in one of two formats depending
   on whether there is a password. */
void mp_lobby_send_game_destination(s32 player_id, s32 channel_id, s32 game_id, s32 locked, s32 password) {
    LobbyMessage request;

    request.f0 = mp_lobby_game_destination_message_type[0];
    request.f4 = 1;
    request.f8 = player_id;
    if (locked != 0) {
        libc_sprintf(request.f1B, mp_lobby_game_password_format, channel_id, game_id, password);
    } else {
        libc_sprintf(request.f1B, mp_lobby_game_destination_format, channel_id, game_id, password);
    }
    mp_message_send(&request);
}
