#include "common.h"
#include "names/core.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Type1 {
    char pad0[0x2F14];
    s32 team;
    char pad2F18[0x10];
    s32 *f2F28;
} Type1;

typedef struct Type0 {
    char pad0[0x194];
    u8 eligibility_checked;
    u8 eligible;
} Type0;

extern void libc_memset(void *, s32, s32);
extern Type0 online_session_state;
extern Type1 *hero_list[];

/* Decides once whether the match is eligible, probably for ranked stats: not when heroes of one
   client sit on different teams, or with fewer than two heroes or teams. */
void func_00546A68(void) {
    u8 team_seen[10];
    s32 players = 0;
    s32 teams = 0;
    s32 i;
    s32 j;

    libc_memset(team_seen, 0, 10);
    online_session_state.eligible = 1;
    for (i = 0; i < 10; i++) {
        if (hero_list[i] != 0) {
            Type1 *hero;
            s32 client;
            s32 team;
            if (team_seen[hero_list[i]->team] == 0) {
                team_seen[hero_list[i]->team] = 1;
                teams++;
            }
            hero = hero_list[i];
            players++;
            client = *hero->f2F28;
            team = hero->team;
            for (j = i + 1; j < 10; j++) {
                if (hero_list[j] != 0) {
                    if (*hero_list[j]->f2F28 == client) {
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
