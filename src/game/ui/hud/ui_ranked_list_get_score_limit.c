#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_ranked_list_score_limit_short_view[];
#define D_2F34C4 (D_2F34C4_[0])

// Returns the word at `ui_ranked_list_score_limit`.
s32 ui_ranked_list_get_score_limit(void) {
    return ui_ranked_list_score_limit;
}
