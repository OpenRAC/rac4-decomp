#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_ranked_list_entry_count_short_view[];
#define D_2F340C (D_2F340C_[0])

// Returns the word at `ui_ranked_list_entry_count`.
s32 ui_ranked_list_get_count(void) {
    return ui_ranked_list_entry_count;
}
