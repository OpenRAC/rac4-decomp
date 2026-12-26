/* cflags: -mno-split-addresses */
#include "ui_object.h"
#include "names/game.h"

s32 gui_set_page_root(s32, s32);

/* Creates gui group 0xF0000 and stores it in context slot 0x17. */
void team_upgrade_create_ui(void) {
    gui_group_create(0xF0000);
    gui_set_page_root(0x17, 0xF0000);
}
