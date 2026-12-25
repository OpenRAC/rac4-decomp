#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_image_type;

/* Returns the image widget's type id. */
s32 ui_image_widget_get_type_id(void) {
    return gui_image_type;
}
