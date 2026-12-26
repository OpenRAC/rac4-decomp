#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern char ui_full_screen_boxes[];
extern char ui_player_boxes[];

/* Marks a box as to be hidden. */
void ui_box_hide(s32 context, s32 box_index)
{
    char *box = context == 4 ? box_index * 52 + ui_full_screen_boxes
                     : (context << 9) + ui_player_boxes + box_index * 52;
    box[0x24] = 0;
}
