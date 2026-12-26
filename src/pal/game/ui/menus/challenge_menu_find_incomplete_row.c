#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct Data {
    u8 a, done, is_new, pad;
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
extern State challenge_menus[];
extern s32 gui_context_current_pal(void), challenge_id_get(s32, s32);
extern Descriptor *challenge_def_get(s32);
static inline s32 locked(Data *d)
{
    return d->done;
}
static inline s32 enabled(Data *d)
{
    return d->is_new;
}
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
   whose second and third mark bytes are clear, or -1. */
s32 challenge_menu_find_incomplete_row(void)
{
    s32 i = 0, row = -1;
    State *menu = (State *)((u32)challenge_menus + (u32)gui_context_current_pal() * 0xB30);
    for (; i < count(&menu->list); i++) {
        if (row == -1) {
            Data *d = item(&menu->list, i)->data;
            if (d->kind != 1) {
                Descriptor *desc = challenge_def_get(challenge_id_get(menu->which, d->id));
                if (desc->available && !locked(d) && !enabled(d))
                    row = i;
            }
        }
    }
    return row;
}
