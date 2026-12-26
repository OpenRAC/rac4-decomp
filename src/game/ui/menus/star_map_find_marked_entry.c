#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 gui_context_current(void);

typedef struct {
    u8 *f0;
    u8 *f4;
    u8 *item;
    u8 pad[0xC];
} ListRow;

typedef struct {
    u8 pad0[0x34];
    ListRow *rows;
    u8 pad38[0x18];
    s32 row_count;
    s32 selected;
} ScrollList;

static inline ListRow *entry_of(ScrollList *list, s32 i)
{
    if (i < 0) {
        i = list->selected;
        if (i < 0) {
            return 0;
        }
    }
    return &list->rows[i];
}

typedef struct {
    u8 pad[0x1EC];
    ScrollList f1EC;
    u8 pad2[0x258 - 0x1EC - sizeof(ScrollList)];
} Type3;

extern Type3 star_map_menus[];

/* Returns the index of the first planet entry with byte +2 set and byte 0 clear, or -1. */
s32 star_map_find_marked_entry(void)
{
    Type3 *menu;
    ScrollList *list;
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
        item = entry_of(&menu->f1EC, i)->item;
        if (item[2] != 0 && item[0] == 0 && first) {
            found = i;
            first = 0;
        }
    }
    return found;
}
