#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Data {
    u8 a, locked, is_new, pad;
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
typedef struct Descriptor {
    u8 pad[0x14];
    s32 available;
} Descriptor;
extern State challenge_menus_short[];
extern s32 gui_context_current(void);
extern s32 challenge_id_get(s32 arg0, s32 arg1);
extern Descriptor *challenge_def_get(s32 arg0);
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
/* Returns the index of the first challenge row whose descriptor word at 0x14 is nonzero and
   whose third mark byte (new) is set, or -1. */
s32 challenge_menu_find_new_row(void)
{
    s32 i = 0, row = -1;
    State *menu = (State *)((u32)challenge_menus_short + (u32)gui_context_current() * 0xB30);
    for (; i < count(&menu->list); i++) {
        if (row == -1) {
            Data *d = item(&menu->list, i)->data;
            if (d->kind != 1) {
                Descriptor *desc = challenge_def_get(challenge_id_get(menu->which, d->id));
                if (desc->available && d->is_new)
                    row = i;
            }
        }
    }
    return row;
}
