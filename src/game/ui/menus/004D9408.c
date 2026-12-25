#include "common.h"
#include "names/game.h"
typedef struct Data {
    const char *label;
    s32 icon;
} Data;
typedef struct Item {
    u8 pad[8];
    Data *data;
    u8 tail[12];
} Item;
typedef struct List {
    u8 pad[0x34];
    Item *items;
    u8 gap[0x18];
    s32 count, index;
} List;
typedef struct State {
    s32 a, b, flags, handle;
    u8 pad[0x98];
    List list;
    u8 tail[0x14];
} State;
extern State D_00321140[];
extern u8 D_001CE2F8[];
extern s32 D_00221B48;
extern s32 gui_context_current(void), func_00499CA0(const void *, s32), ui_id_offset(s32 *, s32), func_00506120(s32, s32), gui_element_set_text(s32, const char *);
extern void func_00499CE0(s32);
static inline s32 count(List *l)
{
    return l->count;
}
static inline Item *selected(List *l)
{
    if (l->index < 0)
        return 0;
    return (Item *)((u32)l->items + (u32)l->index * 24);
}
/* Loads the picture of the selected entry and shows its text in the text box, then clears dirty
   bit 2. */
void func_004D9408(void)
{
    State *page = (State *)((u32)D_00321140 + (u32)gui_context_current() * 0x114);
    if (count(&page->list) > 0) {
        Data *entry = selected(&page->list)->data;
        if (page->handle) {
            func_00499CE0(page->handle);
            page->handle = 0;
        }
        page->handle = func_00499CA0(D_001CE2F8 + entry->icon * 8, -1);
        func_00506120(ui_id_offset(&D_00221B48, 2), page->handle);
        gui_element_set_text(ui_id_offset(&D_00221B48, 6), entry->label);
    }
    page->flags &= ~2;
}
