#include "common.h"
#include "names/game.h"
typedef struct Data {
    u32 pad;
    s32 id;
} Data;
typedef struct Item {
    u8 pad[8];
    Data *data;
    u8 tail[12];
} Item;
typedef struct List {
    u8 pad[0x34];
    Item *items;
    u8 pad38[0x18];
    s32 count, index;
    u8 tail[0x20];
} List;
typedef struct State {
    u8 pad[0xE4];
    List list;
    u8 tail[0xC];
} State;
extern u8 D_00322FC8[];
extern s32 D_00220A30;
extern s32 gui_context_current(void);
static inline s32 count(List *l)
{
    return l->count;
}
static inline Item *item(List *l, s32 i)
{
    if (i < 0) {
        i = l->index;
        if (i < 0)
            return 0;
    }
    return (Item *)((u32)l->items + (u32)i * 24);
}
/* Returns the row whose entry id equals the global id at D_00220A30, or 0. */
s32 func_004DC7D8(void)
{
    State *page = (State *)((u32)D_00322FC8 + (u32)gui_context_current() * 0x168);
    s32 id = D_00220A30;
    s32 i;
    for (i = 0; i < count(&page->list); i++)
        if (item(&page->list, i)->data->id == id)
            return i;
    return 0;
}
