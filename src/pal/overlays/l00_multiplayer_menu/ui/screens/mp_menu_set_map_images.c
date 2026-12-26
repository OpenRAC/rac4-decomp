#include "common.h"
#include "pal/menu_message_pair.h"
#include "names/pal/levels.h"

/* Sets the two images of a menu for the given map identifier; unknown identifiers change
   nothing. */
void mp_menu_set_map_images(void *menu, s32 screen_id) {
    submit_menu_message_pair(menu, screen_id);
}
