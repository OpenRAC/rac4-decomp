#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 gui_context_current(void);

typedef struct {
    u8 *f0;
    u8 *f4;
    u8 *data;
    u8 pad[0xC];
} UiListRow;

typedef struct {
    u8 pad0[0x34];
    UiListRow *rows;
    u8 pad38[0x18];
    s32 row_count;
    s32 selected_row;
} UiList;

static inline UiListRow *entry_of(UiList *list, s32 i)
{
    if (i < 0) {
        i = list->selected_row;
        if (i < 0) {
            return 0;
        }
    }
    return &list->rows[i];
}

typedef struct {
    u8 pad[0x1EC];
    UiList f1EC;
    u8 pad2[0x258 - 0x1EC - sizeof(UiList)];
} Type3;

extern Type3 star_map_menus[];

/* Returns the index of the first entry with bytes 0 and 1 both clear, or -1. */
s32 star_map_find_uncompleted_entry(void)
{
    Type3 *menu;
    UiList *list;
    s32 i;
    s32 found;
    s32 first;
    u8 *item;

    menu = &star_map_menus[gui_context_current()];
    found = -1;
    first = 1;
    list = &menu->f1EC;
    for (i = 0; i < list->row_count; i++) {
        __asm__("" : : : "$9"); /* FAKEMATCH: no instruction; global-alloc gives the size 0x18 the first free register, $t1, which the disc leaves unused in the loop. */
        item = entry_of(&menu->f1EC, i)->data;
        if (item[1] == 0 && item[0] == 0 && first) {
            found = i;
            first = 0;
        }
    }
    return found;
}
