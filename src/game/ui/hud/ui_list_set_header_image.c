#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s8 ui_lists_short[];

/* Sets a context's list byte at 0x44, which turns its header image on. */
void ui_list_set_header_image(s32 context, s8 enabled) {
    s8 *list;

    list = ui_lists_short + (context << 9);
    list[0x44] = enabled;
}
