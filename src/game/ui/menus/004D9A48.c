#include "common.h"
#include "names/game.h"
typedef struct {
    s32 f0, f4;
    void *data;
    char tail[0xC];
} Item;
typedef struct {
    char pad[0x34];
    Item *items;
    char tail[0x18];
    s32 count, index;
} List;
typedef struct {
    s32 f0, f4;
    s32 flags;
    char pad[0xA8];
    List list;
    char pad2[0x14];
    s32 handle;
} State;
extern State D_00321650[];
extern s32 D_00221B68;
extern char D_001CE1B0[];
extern s32 gui_context_current(void), func_00499CA0(void *, s32), ui_id_offset(s32 *, s32), func_00506120(s32, u32);
extern void func_00499CE0(s32);
static inline Item *selected(List *l)
{
    if (l->index < 0)
        return 0;
    return l->items + l->index;
}
/* Loads the picture of the selected entry into the picture widget, releasing the previous one,
   and clears dirty bit 2. */
void func_004D9A48(void)
{
    State *page = D_00321650 + gui_context_current();
    List *list = &page->list;
    if (list->count > 0) {
        Item *item;
        if (page->handle) {
            func_00499CE0(page->handle);
            page->handle = 0;
        }
        item = selected(list);
        page->handle = func_00499CA0(D_001CE1B0 + (*(s32 *)item->data) * 8, -1);
        func_00506120(ui_id_offset(&D_00221B68, 4), page->handle);
    }
    page->flags &= ~2;
}
