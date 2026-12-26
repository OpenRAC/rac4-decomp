#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Data {
    u8 a, locked, enabled, pad;
    s32 id, kind;
} Data;
typedef struct Item {
    u8 pad[8];
    Data *data;
    u8 tail[12];
} Item;
typedef struct List {
    u8 pad[0x34];
    Item *items;
    u8 pad2[0x18];
    s32 count, index;
    u8 tail[0x20];
} List;
typedef struct State {
    u8 pad[0xAB4];
    List list;
    s32 which;
} State;
extern State challenge_menus_short[];
extern s32 current_challenge_index;
extern s32 gui_context_current(void);
static inline s32 count(List *l)
{
    return l->count;
}
static inline Item *item(List *l, s32 index)
{
    if (index < 0) {
        index = l->index;
        if (index < 0)
            return 0;
    }
    return (Item *)((u32)l->items + (u32)index * 24);
}

/* Return the index of the first list entry whose data kind is not 1 and whose id matches `current_challenge_index`, or -1. */
s32 challenge_menu_find_current_row(void)
{
    State *menu = (State *)((u32)challenge_menus_short + (u32)gui_context_current() * 0xB30);
    s32 challenge_id = current_challenge_index;
    s32 row = -1;
    s32 i = 0;
    for (; i < count(&menu->list); i++) {
        if (row == -1) {
            Data *d = item(&menu->list, i)->data;
            if (d->kind != 1) {
                if (d->id == challenge_id)
                    row = i;
            }
        }
    }
    return row;
}
