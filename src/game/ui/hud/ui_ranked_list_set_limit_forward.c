/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_ranked_list_set_score_limit();

/* Calls `ui_ranked_list_set_score_limit` and does nothing else. */
void ui_ranked_list_set_limit_forward(void) {
    ui_ranked_list_set_score_limit();
}
