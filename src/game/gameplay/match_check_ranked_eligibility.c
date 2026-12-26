#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Hero {
    char pad0[0x2F14];
    s32 team;
    char pad2F18[0x10];
    s32 *client;
} Hero;

typedef struct OnlineSessionState {
    char pad0[0x194];
    u8 eligibility_checked;
    u8 eligible;
} OnlineSessionState;

extern void libc_memset(void *, s32, s32);
extern OnlineSessionState online_session_state;
extern Hero *hero_list[];

/* Decides once whether the match is eligible, probably for ranked stats: not when heroes of one
   client sit on different teams, or with fewer than two heroes or teams. */
void match_check_ranked_eligibility(void) {
    u8 team_seen[10];
    s32 players = 0;
    s32 teams = 0;
    s32 i;
    s32 j;

    libc_memset(team_seen, 0, 10);
    online_session_state.eligible = 1;
    for (i = 0; i < 10; i++) {
        if (hero_list[i] != 0) {
            Hero *hero;
            s32 client;
            s32 team;
            if (team_seen[hero_list[i]->team] == 0) {
                team_seen[hero_list[i]->team] = 1;
                teams++;
            }
            hero = hero_list[i];
            players++;
            client = *hero->client;
            team = hero->team;
            for (j = i + 1; j < 10; j++) {
                if (hero_list[j] != 0) {
                    if (*hero_list[j]->client == client) {
                        if (hero_list[j]->team != team) {
                            online_session_state.eligible = 0;
                            break;
                        }
                    }
                }
            }
        }
    }
    if (online_session_state.eligible == 0 || players < 2 || teams < 2) {
        online_session_state.eligible = 0;
    }
    online_session_state.eligibility_checked = 1;
}
