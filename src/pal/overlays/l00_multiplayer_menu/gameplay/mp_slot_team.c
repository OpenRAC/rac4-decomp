#include "common.h"
#include "pal/profile_001721E0.h"
#include "pal/l00_roster_001E0DF8.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

/* Returns the team of a player slot, from the net state when the slot is marked in use there,
   otherwise from the match results. */
s32 mp_slot_team(s32 slot)
{
    const Type4 *profile = &online_session_state_pal;

    if (profile->slotState[slot] == 0)
        return match_results.team[slot];
    return profile->slotTeams[slot];
}
