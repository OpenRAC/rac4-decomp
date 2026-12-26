#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_ranked_list_marked_count_short_view[];
#define D_2F3410 (D_2F3410_[0])

// Returns the word at `ui_ranked_list_marked_count`.
s32 ui_ranked_list_get_marked_count(void) {
    return ui_ranked_list_marked_count;
}
