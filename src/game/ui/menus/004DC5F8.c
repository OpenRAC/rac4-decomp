#include "common.h"
#include "names/game.h"
typedef struct Obj {
    u8 pad[0x23];
    u8 f23;
} Obj;
typedef struct Data {
    u8 pad[8];
    Obj *obj;
    s32 fC;
    s32 f10, f14, f18, f1C, f20;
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
    u8 tail[0x1C];
} List;
typedef struct State {
    u32 f0;
    s32 f4;
    u8 pad[0xDC];
    List list;
    s32 f158;
    u8 tail[0xC];
} State;
typedef struct Slot {
    u8 pad[8];
    Obj *obj;
    u8 tail[0x18];
} Slot;
typedef struct Desc {
    s32 a, b;
} Desc;
extern u8 D_00322FC8[];
extern s32 D_00221B88;
extern Desc D_001CE328[];
extern Slot D_00323130[];
extern s32 gui_context_current(void);
extern void func_0046E728(Obj *);
extern void moby_update_pose(Obj *);
extern void moby_update_bounds(Obj *);
extern u32 func_00499CA0(void *descriptor, s32 sectorBase);
extern void func_00499CE0(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_text(u32, const char *);
extern s32 func_00506120(u32 id, u32 value);
static inline Item *current(List *l)
{
    s32 i = l->index;
    if (i < 0)
        return 0;
    return (Item *)((u32)l->items + (u32)i * 24);
}
/* Shows the texts, picture and model of the selected entry, hiding the other six models, and
   clears dirty bit 2. */
void func_004DC5F8(void)
{
    State *page = (State *)((u32)D_00322FC8 + (u32)gui_context_current() * 0x168);
    List *list = &page->list;
    Data *entry;
    s32 i;
    if (list->count > 0) {
        entry = current(list)->data;
        gui_element_set_text(ui_id_offset(&D_00221B88, 9), (const char *)entry->f10);
        gui_element_set_text(ui_id_offset(&D_00221B88, 0x10), (const char *)entry->f14);
        gui_element_set_text(ui_id_offset(&D_00221B88, 0xC), (const char *)entry->f18);
        gui_element_set_text(ui_id_offset(&D_00221B88, 0x11), (const char *)entry->f1C);
        gui_element_set_text(ui_id_offset(&D_00221B88, 0xA), (const char *)entry->f20);
        if (page->f158 != 0) {
            func_00499CE0(page->f158);
            page->f158 = 0;
        }
        page->f158 = func_00499CA0(&D_001CE328[entry->fC], -1);
        func_00506120(ui_id_offset(&D_00221B88, 4), page->f158);
        for (i = 0; i < 6; i++) {
            Obj *moby = D_00323130[i].obj;
            moby->f23 = 0;
            func_0046E728(moby);
            moby_update_pose(moby);
            moby_update_bounds(moby);
        }
        entry->obj->f23 = 0x80;
        func_0046E728(entry->obj);
        moby_update_pose(entry->obj);
        moby_update_bounds(entry->obj);
    }
    page->f4 &= ~2;
}
