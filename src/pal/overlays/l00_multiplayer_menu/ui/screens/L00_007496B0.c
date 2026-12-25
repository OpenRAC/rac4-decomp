#include "common.h"
#include "pal/menu_message_pair.h"

/* Sets the two footer prompts of a menu for the given screen identifier; unknown identifiers
   change nothing. */
void func_L00_007496B0(void *menu, s32 screen_id) {
    submit_menu_message_pair(menu, screen_id);
}
