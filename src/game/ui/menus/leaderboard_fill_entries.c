#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct LeaderboardEntries { s32 name0; s32 amount0; s32 marker0; s32 name1; s32 amount1; s32 marker1; s32 name2; s32 amount2; s32 marker2; s32 name3; s32 amount3; s32 marker3; s32 name4; s32 amount4; s32 marker4; s32 name5; s32 amount5; s32 marker5; s32 name6; s32 amount6; s32 marker6; s32 name7; s32 amount7; s32 marker7; s32 name8; s32 amount8; s32 marker8; s32 name9; s32 amount9; s32 marker9; s32 name10; s32 amount10; s32 marker10; s32 name11; s32 amount11; s32 marker11; s32 name12; s32 amount12; s32 marker12; } LeaderboardEntries;
extern LeaderboardEntries leaderboard_entries;
extern s32 player_dread_points[];
extern s32 text_get(s32);
/* Fills the 13 leaderboard entries with their names, amounts and marker kinds; the last one is
   the player, with the current bolts. */
void leaderboard_fill_entries(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;

    leaderboard_entries.name0 = text_get(0x31E3);
    leaderboard_entries.marker0 = 2;
    leaderboard_entries.amount0 = 0x43C2E;
    temp_v0 = text_get(0x31E4);
    leaderboard_entries.marker1 = 1;
    leaderboard_entries.name1 = temp_v0;
    leaderboard_entries.amount1 = 0x393A0;
    temp_v0_2 = text_get(0x31E5);
    leaderboard_entries.marker2 = 1;
    leaderboard_entries.name2 = temp_v0_2;
    leaderboard_entries.amount2 = 0x313E4;
    temp_v0_3 = text_get(0x31E6);
    leaderboard_entries.marker3 = 2;
    leaderboard_entries.name3 = temp_v0_3;
    leaderboard_entries.amount3 = 0x23988;
    temp_v0_4 = text_get(0x31E7);
    leaderboard_entries.marker4 = 1;
    leaderboard_entries.name4 = temp_v0_4;
    leaderboard_entries.amount4 = 0x200E4;
    temp_v0_5 = text_get(0x31E8);
    leaderboard_entries.marker5 = 1;
    leaderboard_entries.name5 = temp_v0_5;
    leaderboard_entries.amount5 = 0x1E7E4;
    temp_v0_6 = text_get(0x31E9);
    leaderboard_entries.marker6 = 2;
    leaderboard_entries.name6 = temp_v0_6;
    leaderboard_entries.amount6 = 0x192BC;
    leaderboard_entries.name7 = text_get(0x31EA);
    leaderboard_entries.amount7 = 0x17AE8;
    leaderboard_entries.marker7 = 0;
    temp_v0_7 = text_get(0x31EB);
    leaderboard_entries.marker8 = 2;
    leaderboard_entries.name8 = temp_v0_7;
    leaderboard_entries.amount8 = 0x13240;
    temp_v0_8 = text_get(0x31EC);
    leaderboard_entries.marker9 = 1;
    leaderboard_entries.name9 = temp_v0_8;
    leaderboard_entries.amount9 = 0x11620;
    leaderboard_entries.name10 = text_get(0x31ED);
    leaderboard_entries.amount10 = 0xDEA8;
    leaderboard_entries.marker10 = 0;
    leaderboard_entries.name11 = text_get(0x31EE);
    leaderboard_entries.amount11 = 0xAFC8;
    leaderboard_entries.marker11 = 0;
    leaderboard_entries.name12 = text_get(0x2CF4);
    leaderboard_entries.marker12 = 0;
    leaderboard_entries.amount12 = (s32) player_dread_points[0];
}
