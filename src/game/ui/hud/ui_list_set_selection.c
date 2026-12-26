#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_lists_short[];

/* Sets the selected row of a context's list. */
void ui_list_set_selection(s32 context, s32 row) {
    s32 *p = (s32 *)(ui_lists_short + (context << 9));
    p[11] = row;
}
