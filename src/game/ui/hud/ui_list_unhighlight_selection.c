#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    u8 f0;
    char p1[11];
} MenuListItem;
typedef struct {
    char p0[0x2C];
    s32 selected_row;
    char p30[12];
    MenuListItem *items;
    char p40[0x1C0];
} MenuList;
extern MenuList ui_lists[];
extern s32 gui_context_current(void);
extern s32 gui_element_set_color(u32, u32);

static inline u32 add(u32 a, u32 b)
{
    return a + b;
}

/* Restores the unselected color of the current list's selected row, gray or darker depending on
   the item's first byte. */
void ui_list_unhighlight_selection(void)
{
    s32 context = gui_context_current();
    MenuList *list = &ui_lists[context];
    s32 row = list->selected_row;
    if (list->items[row].f0)
        gui_element_set_color(add((u32)context << 6, add((u32)row << 1, 0x14000E)),
                      0x80808080);
    else
        gui_element_set_color(add((u32)context << 6, add((u32)row << 1, 0x14000E)),
                      0x80404040);
}
