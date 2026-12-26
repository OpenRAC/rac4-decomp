#include "common.h"
#include "pal/menu_message_pair.h"
#include "names/pal/levels.h"

void create_game_menu_set_map_images(void *menu, s32 identifier) {
    submit_menu_message_pair(menu, identifier);
}
