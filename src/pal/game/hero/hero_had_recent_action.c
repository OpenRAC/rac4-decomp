#include "common.h"
#include "pal/player_action_history.h"
#include "names/pal/game.h"

/* Tells whether the action is in the hero's recent primary action history, no older than maxAge. */
s32 hero_had_recent_action(const PlayerActionHistory *history, s32 id, s32 max_age)
{
    return player_action_history_has_action(history, id, max_age, 0);
}
