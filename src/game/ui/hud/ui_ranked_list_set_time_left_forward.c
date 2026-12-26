/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_ranked_list_set_time();

/* Calls `ui_ranked_list_set_time` and does nothing else. */
void ui_ranked_list_set_time_left_forward(void) {
    ui_ranked_list_set_time();
}
