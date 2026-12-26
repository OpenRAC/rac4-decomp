#include "common.h"
#include "pal/player_action_history.h"
#include "names/levels.h"

/* Adapted from the matched PAL secondary-history routine at L00_006CDCC0. */
s32 hero_action_history_has_secondary(const PlayerActionHistory *history, s32 id, s32 maxAge)
{
    return player_action_history_has_action(history, id, maxAge, 1);
}
