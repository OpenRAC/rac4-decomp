#include "common.h"
#include "pal/player_action_history.h"
#include "names/levels.h"

/* Returns whether the action appears in the player's primary action history within maxAge of
   now. */
s32 hero_action_history_has(const PlayerActionHistory *history, s32 id, s32 max_age)
{
    return player_action_history_has_action(history, id, max_age, 0);
}
