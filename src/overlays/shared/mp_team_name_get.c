#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern const s32 mp_team_name_text_ids[];
extern const char *text_get(s32 id);

/* Resolve the localized display text for the selected index. */
const char *mp_team_name_get(s32 index)
{
    return text_get(mp_team_name_text_ids[index]);
}
