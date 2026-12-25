/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Lobby Lobby;
struct Lobby {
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

s32 func_L00_00765238(s32);
s32 func_L00_00766300(s32);
s32 func_L00_00766EB8(s32);
s32 func_L00_0076CB98(s32);
s32 func_L00_0076E620(s32);
s32 func_L00_00770340(s32);
s32 func_L00_00770DB0(s32);
s32 func_L00_00771A48(s32);
s32 func_L00_00772B88(s32);
s32 mp_lobby_clear_errors();
s32 func_L00_00775868(s32);
s32 func_L00_00776698(s32);
s32 func_L00_00777150(s32);
s32 func_L00_00779248(s32);
s32 func_L00_0077B958(s32);

/* Clears the lobby errors and resets every lobby sub-object (account, lists, game, channel, news
   and so on). */
void func_L00_00773B18(Lobby *lobby) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;

    mp_lobby_clear_errors();
    func_L00_00765238(lobby->account);
    func_L00_00766300(lobby->buddies);
    func_L00_00766EB8(lobby->clan);
    temp_a0 = lobby->f40;
    if (temp_a0 != 0) {
        func_L00_0076CB98(temp_a0);
    }
    temp_a0_2 = lobby->game_list;
    if (temp_a0_2 != 0) {
        func_L00_00770340(temp_a0_2);
    }
    func_L00_0076E620(lobby->game);
    func_L00_00770DB0(lobby->ignore);
    func_L00_00771A48(lobby->ladder);
    temp_a0_3 = lobby->cities;
    if (temp_a0_3 != 0) {
        func_L00_00772B88(temp_a0_3);
    }
    temp_a0_4 = lobby->mail;
    if (temp_a0_4 != 0) {
        func_L00_00775868(temp_a0_4);
    }
    func_L00_00776698(lobby->player_lookup);
    func_L00_00777150(lobby->channel);
    func_L00_00779248(lobby->session);
    func_L00_0077B958(lobby->news);
}
