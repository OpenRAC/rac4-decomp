#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Item {
    u8 pad0[0x4];
    s32 x4;
    s32 x8;
} Item;

typedef struct Row {
    u8 pad0[0x8];
    Item *x8;
    u8 padC[0xC];
} Row;

typedef struct List {
    u8 pad0[0x34];
    Row *rows;
    u8 pad38[0x18];
    s32 count;
    s32 cursor;
} List;

typedef struct Page {
    u8 pad0[0x1EC];
    List list;
    u8 pad244[0x14];
} Page;

typedef struct Level {
    u8 pad0[0x300];
    u8 x300;
    u8 pad301[0x3];
} Level;

extern Page star_map_menus[];
extern Level level_progress[];
extern s32 current_level;
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 gui_context_current_pal(void);

static inline Row *rowAt(List *l, s32 idx)
{
    if (idx < 0) {
        idx = l->cursor;
    }
    if (idx < 0) {
        return 0;
    }
    return &l->rows[idx];
}

/* Unless the current level's progress has flag bit 3, returns the index of the current level's
   planet entry, or -1. */
s32 star_map_find_current_planet_entry(void)
{
    s32 ctx = gui_context_current_pal();
    Page *p = &star_map_menus[ctx];
    List *list;
    Item *item;
    s32 found = -1;
    s32 i;
    s32 v;
    s32 f;
    Level *lv;

    lv = &level_progress[(current_level - 1) % 20];
    f = lv->x300;
    if (!((f >> 3) & 1)) {
        list = &p->list;
        for (i = 0; i < list->count; i++) {
            item = rowAt(&p->list, i)->x8;
            v = item->x4;
            if (is_online_game == 0 && D_0021EE58 == 1) {
                v += 0x14;
            }
            if (v == current_level && item->x8 == 0) {
                found = i;
            }
        }
    }
    return found;
}
