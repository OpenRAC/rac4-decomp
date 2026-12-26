#include "common.h"
#include "names/core.h"

extern s32 D_00172184_[];
#define D_00172184 (D_00172184_[0])

/* Picks the team value for a player: when the flag is set, wraps the requested value into the
   range allowed by the mode (the count at D_00172184 for modes 2 to 4, else 4 or 2); otherwise
   returns the fallback index. */
s32 net_pick_team(s32 mode, s32 teams_enabled, s32 wanted_team, s32 fallback) {
    s32 team = wanted_team;

    if (teams_enabled != 0) {
        if ((u32)(mode - 2) < 3U) {
            if (wanted_team >= D_00172184) {
                team = wanted_team - D_00172184;
            } else {
                team = (wanted_team <= -1) ? (D_00172184 + wanted_team) : wanted_team;
            }
        } else if (mode == 1) {
            team = ((u32)wanted_team >= 4U) ? (wanted_team & 3) : wanted_team;
        } else {
            team = ((u32)wanted_team >= 2U) ? (wanted_team & 1) : wanted_team;
        }
    } else {
        team = fallback;
    }
    return team;
}
