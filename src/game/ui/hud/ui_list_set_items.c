#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct UiListItem {
    u8 enabled;
    u8 pad[3];
    const char *text;
    s32 data;
} UiListItem;
typedef struct State {
    u8 pad[0x30];
    s32 count, remaining, unused;
    const UiListItem *items;
    u8 tail[0x1C0];
} State;
extern State ui_lists[];
extern s32 gui_element_set_visible(u32, s32), gui_element_set_text(u32, const char *), gui_element_set_color(u32, u32);
/* Sets the items of a list: shows and colors one row per item and hides the rest of the eight. */
void ui_list_set_items(s32 context, s32 count, const UiListItem *items)
{
    s32 i;
    State *list = (State *)((u32)ui_lists + ((u32)context << 9));
    list->items = items;
    list->remaining = count;
    list->count = count;
    if (count > 0) {
        const UiListItem *q = items;
        u32 b = 0x14000E + ((u32)context << 6), a = 0x14000D + ((u32)context << 6);
        s32 left = count;
        do {
            gui_element_set_visible(a, 1);
            gui_element_set_visible(b, 1);
            gui_element_set_text(b, q->text);
            if (q->enabled)
                gui_element_set_color(b, 0x80808080);
            else
                gui_element_set_color(b, 0x80404040);
            q++;
            b += 2;
            left--;
            a += 2;
        } while (left);
    }
    for (i = count; i < 8; i++) {
        gui_element_set_visible(0x14000D + (u32)i * 2 + ((u32)context << 6), 0);
        gui_element_set_visible(0x14000E + (u32)i * 2 + ((u32)context << 6), 0);
    }
}
