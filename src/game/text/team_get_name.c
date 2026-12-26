#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 text_get(s32);
extern s32 team_name_text_ids[];

/* Looks up the game text for the id at this index of a table; callers use the index as a team
   number and format the result as the team's name. */
const char *team_get_name(s32 team) {
    return text_get(team_name_text_ids[team]);
}
