/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MpLobby MpLobby;
struct MpLobby {
    char _p0[0x34];
    s32 account;
    s32 buddies;
    s32 clan;
    s32 f40;
    s32 game_list;
    s32 game;
    s32 ignore;
    s32 ladder;
    s32 cities;
    s32 mail;
    s32 player_lookup;
    s32 channel;
    s32 session;
    s32 news;
};

s32 mp_account_reset(s32);
s32 mp_buddies_reset(s32);
s32 mp_clan_reset(s32);
s32 net_file_pool_init(s32);
s32 mp_game_reset(s32);
s32 mp_game_list_reset(s32);
s32 mp_ignore_reset(s32);
s32 mp_ladder_reset(s32);
s32 mp_cities_reset(s32);
s32 mp_lobby_clear_errors();
s32 mp_mail_reset(s32);
s32 mp_player_lookup_reset(s32);
s32 mp_channel_reset(s32);
s32 mp_session_reset(s32);
s32 mp_news_reset(s32);

/* Clears the lobby errors and resets every lobby sub-object (account, lists, game, channel, news
   and so on). */
void mp_lobby_reset(MpLobby *lobby) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;

    mp_lobby_clear_errors();
    mp_account_reset(lobby->account);
    mp_buddies_reset(lobby->buddies);
    mp_clan_reset(lobby->clan);
    temp_a0 = lobby->f40;
    if (temp_a0 != 0) {
        net_file_pool_init(temp_a0);
    }
    temp_a0_2 = lobby->game_list;
    if (temp_a0_2 != 0) {
        mp_game_list_reset(temp_a0_2);
    }
    mp_game_reset(lobby->game);
    mp_ignore_reset(lobby->ignore);
    mp_ladder_reset(lobby->ladder);
    temp_a0_3 = lobby->cities;
    if (temp_a0_3 != 0) {
        mp_cities_reset(temp_a0_3);
    }
    temp_a0_4 = lobby->mail;
    if (temp_a0_4 != 0) {
        mp_mail_reset(temp_a0_4);
    }
    mp_player_lookup_reset(lobby->player_lookup);
    mp_channel_reset(lobby->channel);
    mp_session_reset(lobby->session);
    mp_news_reset(lobby->news);
}
