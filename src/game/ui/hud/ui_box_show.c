#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad00[0x24];
    u8 flag24;
    u8 pad25[0xF];
} Record;

extern Record ui_full_screen_boxes[];
extern u8 ui_player_boxes[];

/* Marks a box as to be shown. */
void ui_box_show(s32 context, s32 box_index)
{
    Record *box;

    if (context == 4) {
        box = &ui_full_screen_boxes[box_index];
    } else {
        box = (Record *)(ui_player_boxes + (context << 9)) + box_index;
    }
    box->flag24 = 1;
}
