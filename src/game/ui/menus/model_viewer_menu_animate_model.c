#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct Obj {
    u8 pad[0x60];
    s32 color;
} Obj;
typedef struct Data {
    u8 pad[8];
    Obj *obj;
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
extern u8 model_viewer_menus[];
extern s32 frame_counter;
extern s32 gui_context_current(void);
extern f32 math_sin(f32);
extern void gui_moby_animate_and_draw(Obj *);
extern void moby_update_pose(Obj *);
extern void moby_update_bounds(Obj *);
static inline Item *current(List *l)
{
    s32 i = l->index;
    if (i < 0)
        return 0;
    return (Item *)((u32)l->items + (u32)i * 24);
}
/* Pulses the color of the selected entry's model and updates it. */
void model_viewer_menu_animate_model(void)
{
    State *page = (State *)((u32)model_viewer_menus + (u32)gui_context_current() * 0x168);
    List *list = &page->list;
    Data *entry;
    Obj *moby;
    s32 brightness;
    if (list->count == 0)
        return;
    entry = current(list)->data;
    if (entry == 0)
        return;
    moby = entry->obj;
    if (moby == 0)
        return;
    brightness = math_sin((f32)((frame_counter & 0x3F) - 0x20) * 0.09817477f) * 32.0f + 96.0f;
    moby->color = (brightness << 24) | (brightness << 16) | (brightness << 8) | 0x80;
    gui_moby_animate_and_draw(moby);
    moby_update_pose(moby);
    moby_update_bounds(moby);
}
