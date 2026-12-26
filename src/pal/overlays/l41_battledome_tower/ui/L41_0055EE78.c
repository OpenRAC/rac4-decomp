#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"

typedef struct LeaderScoreEntry {
    s32 f0;
    f32 f4;
    u8 pad8[0x14];
    s32 f1C;
    s32 f20;
    u8 pad24[0xC];
    s32 f30;
} LeaderScoreEntry;

extern void team_scoreboard_get_teams(u8 **, u8 **);
extern u8 leader_score_entries_changed_l41[];
extern LeaderScoreEntry leader_score_entries_l41[];

/* Picks a record by matching the id against two player ids, marks the data dirty, and sets the
   record's value with its timer at 1. */
void func_L41_0055EE78(s32 id, s32 value) {
    u8 *p[2];

    team_scoreboard_get_teams(&p[0], &p[1]);
    if (*(s32 *)p[0] == id) {
        id = 0;
    } else if (*(s32 *)p[1] == id) {
        id = 1;
    }
    leader_score_entries_changed_l41[0] = 1;
    leader_score_entries_l41[id].f1C = -1;
    leader_score_entries_l41[id].f20 = value;
    leader_score_entries_l41[id].f4 = 1.0f;
}
