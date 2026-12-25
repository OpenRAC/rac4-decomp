#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 *libc_memset(u8 *, s32, s32);
extern s32 *hero_list[];

s32 team_count = 0;

/* Counts the different teams among the heroes, at least 2, and remembers the count; later calls
   return the stored value. */
s32 match_get_team_count(void)
{
    u8 seen[11];
    s32 **p;
    s32 *hero;
    s32 team;
    s32 i;

    if (team_count == 0) {
        libc_memset(seen, 0, 11);
        p = hero_list;
        for (i = 9; i >= 0; i--) {
            hero = *p;
            if (hero != 0) {
                team = hero[3013];
                if (team < 11) {
                    if (seen[team] == 0) {
                        team_count++;
                        seen[hero[3013]] = 1;
                    }
                }
            }
            p++;
        }
        if (team_count < 2) {
            team_count = 2;
        }
    }
    return team_count;
}
