#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern const s32 mp_result_team_name_text_ids[];
extern const char *text_get(s32 id);

/* Returns the name of a team, for the results screens. */
const char *mp_get_team_name_text(s32 index)
{
    return text_get(mp_result_team_name_text_ids[index]);
}
