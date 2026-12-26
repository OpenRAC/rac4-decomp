#include "pal/request_761c88.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 mp_lobby_game_destination_message_type[];
extern s8 mp_lobby_game_password_format[];
extern s8 mp_lobby_game_destination_format[];
extern s32 libc_sprintf(s8 *dst, s8 *format, ...);
extern s32 mp_message_send(PalRequest761C88 *);

/* Sends a player the game destination: two ids and a password, in one of two formats depending
   on whether there is a password. */
s32 mp_lobby_send_game_destination(s32 id, u32 first, u32 second, s32 with_text, const char *text)
{
    PalRequest761C88 request;

    request.word_00 = mp_lobby_game_destination_message_type[0];
    request.word_04 = 1;
    request.word_08 = id;
    if (with_text != 0) {
        libc_sprintf((s8 *)request.text_1b, mp_lobby_game_password_format, first, second, text);
    } else {
        libc_sprintf((s8 *)request.text_1b, mp_lobby_game_destination_format, first, second);
    }
    return mp_message_send(&request);
}
