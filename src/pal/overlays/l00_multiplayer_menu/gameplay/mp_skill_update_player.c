/* cflags: @divpad */
#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct MatchResults {
    u8 pad0[8];
    s32 game_mode;
    u8 padC[0x1C - 0xC];
    s32 winning_team;
    s32 winning_slot;
    u8 pad24[0x500 - 0x24];
    s32 team[10];
    s16 h528[10][9];
    s16 h5DC[10][9];
    s16 h690[10];
    s16 h6A4[10];
    s16 h6B8[10];
    u8 pad6CC[0x71C - 0x6CC];
    u8 b71C[0x28];
    u8 b744[0x14];
    f32 f758[10];
    f32 f780[10];
    u8 pad7A8[0x860 - 0x7A8];
    s16 h860[10];
    s16 h874[10];
} MatchResults;

typedef struct OnlineSession {
    u8 pad0[0x164];
    s32 x164[5];
    s32 x178;
} OnlineSession;

extern MatchResults match_results;
extern OnlineSession online_session_state_pal;
extern s32 mp_stats_mode_block_index(s32);
extern s32 mp_skill_slot_in_use(s32);
extern s32 mp_skill_average_rating(s32 *);

/* Folds the finished match into a player's lifetime, mode and weapon stats and the clan totals,
   then caches the mode ratings and overall rating in the net state. stats[5] becomes the
   disconnect percentage. */
void mp_skill_update_player(s32 *stats, s32 *clan_stats, s32 slot, f32 rating) {
    s32 won;
    s32 lost;
    s32 my_team;
    s32 mode_index;
    s32 j;
    s32 m;
    s32 *p;
    s32 *q;
    f32 disconnect_pct;

    my_team = match_results.team[slot];
    won = 0;
    lost = 0;
    if (match_results.winning_team != -1) {
        if (match_results.winning_team == my_team) {
            won = 1;
        } else {
            lost = 1;
        }
    }
    if (match_results.winning_slot != -1) {
        if (match_results.winning_slot == slot) {
            won = 1;
        } else {
            lost = 1;
        }
    }
    stats[3] += won;
    stats[4] += lost;
    stats[6] += match_results.h6A4[slot];
    disconnect_pct = (f32)stats[9];
    stats[7] += match_results.h6B8[slot];
    stats[8]++;
    disconnect_pct = disconnect_pct / (f32)stats[8];
    disconnect_pct *= 100.0f;
    stats[10] = 0;
    stats[1] = 0;
    stats[0x48] += match_results.h860[slot];
    stats[0x47] += match_results.h874[slot];
    if (1.0f < disconnect_pct) {
        stats[5] = disconnect_pct;
    } else {
        stats[5] = 0;
    }
    mode_index = mp_stats_mode_block_index(match_results.game_mode);
    clan_stats[2] += won;
    clan_stats[3] += lost;
    for (j = 0; j < 10; j++) {
        if (mp_skill_slot_in_use(j) != 0 && match_results.team[j] == my_team) {
            clan_stats[0] += match_results.h6A4[j];
            clan_stats[1] += match_results.h6B8[j];
        }
    }
    p = (s32 *)(mode_index * 4 + (u32)stats);
    p[0] = rating;
    p[1] += won;
    p[2] += lost;
    p[3]++;
    p[4] += match_results.h6A4[slot];
    p[5] += match_results.h6B8[slot];
    switch (match_results.game_mode) {
    case 0:
        stats[0x17] += match_results.b71C[slot];
        break;
    case 1:
        stats[0x1E] += match_results.b744[slot];
        break;
    case 2:
        break;
    case 3:
        stats[0x25] += (s32)match_results.f758[slot];
        break;
    case 4:
        stats[0x2C] += (s32)match_results.f780[slot];
        break;
    }
    q = stats;
    for (m = 0; m < 8; m++) {
        q[0x2D] += match_results.h528[slot][m];
        q[0x2E] += match_results.h5DC[slot][m];
        q += 3;
    }
    stats[0x49] += match_results.h528[slot][8];
    stats[0x4A] += match_results.h5DC[slot][8];
    stats[0x46] += match_results.h690[slot];
    stats[2] = mp_skill_average_rating(stats);
    for (j = 0; j < 5; j++) {
        online_session_state_pal.x164[j] = stats[mp_stats_mode_block_index(j)];
    }
    online_session_state_pal.x178 = stats[2];
}
