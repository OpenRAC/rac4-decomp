#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_ranked_list_match_time_short_view[];
#define D_2F34C8 (D_2F34C8_[0])

// Returns the word at `ui_ranked_list_match_time`.
s32 ui_ranked_list_get_time(void) {
    return ui_ranked_list_match_time;
}
