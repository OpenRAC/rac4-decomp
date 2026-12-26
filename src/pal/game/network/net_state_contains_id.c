#include "common.h"

#include "pal/profile_001721E0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

/* Returns 1 when id is in the online session state's list of ids. */
s32 net_state_contains_id(s32 id) {
    s32 i;

    for (i = 0; i < online_session_state_pal.f1C; i++) {
        if ((&online_session_state_pal.f228)[i] == id) {
            return 1;
        }
    }
    return 0;
}
