/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 ui_ranked_list_add();

/* Calls `ui_ranked_list_add` and does nothing else. */
void ui_ranked_list_add_forward(void) {
    ui_ranked_list_add();
}
