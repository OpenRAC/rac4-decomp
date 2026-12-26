#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern void ui_ranked_list_set_priority(s32 row, s32 value);

/* Passes a row and a value on to `ui_ranked_list_set_priority`. */
void ui_ranked_list_set_priority_forward(s32 row, s32 value)
{
    ui_ranked_list_set_priority(row, value);
}
