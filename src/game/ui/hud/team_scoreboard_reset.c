#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    u8 prefix[0x1C];
    s32 first, second;
    u8 suffix[0x10];
} Record;
typedef struct {
    u8 prefix[0xC];
    s32 first, second;
    u8 suffix[8];
} State;
extern State team_scoreboard_state;
extern Record team_scoreboard_teams[2];
extern void fill_words(void *, s32, u32);
/* Clears the team scoreboard state and both team records and sets their index fields to -1. */
void team_scoreboard_reset(void)
{
    s32 *record;
    s32 i;
    fill_words(&team_scoreboard_state, 0, sizeof(team_scoreboard_state));
    fill_words(team_scoreboard_teams, 0, sizeof(team_scoreboard_teams));
    record = &team_scoreboard_teams[0].second;
    for (i = 1; i >= 0; i--, record = (s32 *)((u8 *)record + 0x34)) {
        record[-1] = -1;
        record[0] = -1;
    }
    team_scoreboard_state.first = -1;
    team_scoreboard_state.second = -1;
}
