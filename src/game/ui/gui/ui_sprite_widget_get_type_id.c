#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_sprite_type;

/* Returns the sprite widget's type id. */
s32 ui_sprite_widget_get_type_id(void) {
    return gui_sprite_type;
}
