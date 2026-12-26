#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 func_004CA8E8(void);
extern s32 level_change_pending;
extern s32 next_level;
/* Start the operation and select its resulting state. */
void save_select_start_game(void)
{
    s32 state;
    level_change_pending = 1;
    state = func_004CA8E8() ? 21 : 1;
    next_level = state;
}
