#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 prefix[0x50];
    s32 count, index;
} List;
typedef struct {
    u8 prefix[0x10];
    u32 flags;
    u8 gap[0xAA0];
    List list;
    u8 tail[0x24];
} State;
extern State challenge_menus[];
extern s32 gui_context_current_pal(void);
extern void ui_list_select_previous(List *);
extern void ui_list_select_next(List *);
extern void ui_play_sound(s32);
/* Steps the challenge list one way or the other when it has two or more rows, plays sound 10 and
   sets flag bits 0 and 1. */
void challenge_menu_move_cursor(s32 direction)
{
    s32 context = gui_context_current_pal();
    State *menu = challenge_menus + context;
    List *list = &menu->list;
    if (list->count >= 2) {
        if (direction)
            ui_list_select_previous(list);
        else
            ui_list_select_next(list);
        if (menu->list.count >= 2)
            ui_play_sound(10);
        else
            ui_play_sound(4);
        challenge_menus[context].flags |= 3;
    }
}
