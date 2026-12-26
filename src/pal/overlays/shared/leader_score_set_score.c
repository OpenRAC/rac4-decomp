/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"

extern s32 libc_sprintf(s8 *, s8 *, ...);
extern void team_scoreboard_get_teams(s32 **, s32 **);
extern u8 leader_score_number_format[];
extern u8 leader_score_entries[];

/* Update the selected entry and its formatted value when it changes. */
void leader_score_set_score(s32 index, f32 value) {
    s32 *first;
    s32 *second;
    s32 offset;
    s32 integer;
    u8 *entry;

    team_scoreboard_get_teams(&first, &second);
    if (*first == index) {
        index = 0;
    } else if (*second == index) {
        index = 1;
    }
    offset = index * 0x34;
    integer = (s32)value;
    entry = offset + leader_score_entries;
    if (integer != *(s32 *)entry) {
        *(s32 *)entry = integer;
        if (integer == 0) {
            entry[0x10] = 0;
            return;
        }
        libc_sprintf((s8 *)(offset + leader_score_entries + 0x10), (s8 *)leader_score_number_format, integer);
    }
}
