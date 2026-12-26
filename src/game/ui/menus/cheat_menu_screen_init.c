/* cflags: -G16 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x50];
    s32 entries;
} List;

typedef struct {
    s32 phase;
    s32 selected;
    s32 count;
    s32 first;
    s32 second;
    s32 third;
    u8 pad18[0x120];
    List list;
    u8 pad18C[0x18];
} Screen;

extern s32 cheat_menu_widgets;
extern u8 cheat_menu_image_assets[];
extern Screen cheat_menu_screens[];
extern u8 cheat_values[14];
extern u8 cheat_values_before_menu[14];

extern s32 gui_context_current(void);
extern void cheat_menu_open(void);
extern s32 ui_id_offset(s32 *group, s32 index);
extern void ui_window_set_rect_from_element(s32 context, s32 index, s32 handle);
extern void ui_windows_set_count(s32 context, s32 count);
extern void ui_box_attach_before(s32 context, s32 index, s32 group, s32 handle, s32 mode);
extern void ui_boxes_set_count(s32 context, s32 count);
extern void ui_list_set_selected(List *, s32);
extern s32 asset_cache_request(void *descriptor, s32 owner);
extern s32 gui_element_set_image_index(s32 handle, u32 value);
extern s32 gui_image_set_source(u32 handle, u32 resource);

/* Redraws a list that has entries. */
static __inline__ void refresh(List *list) {
    if (list->entries > 0) {
        ui_list_set_selected(list, 0);
    }
}

/* Sets up the screen of the current context: its menu widgets, its pictures and a copy of the default names. */
void cheat_menu_screen_init(void) {
    s32 context = gui_context_current();
    Screen *screen = &cheat_menu_screens[context];
    u8 *descriptor;
    s32 group;
    s32 i;
    u8 *dst;
    u8 *src;

    cheat_menu_open();
    screen->phase = 1;
    screen->selected = 0;
    ui_window_set_rect_from_element(context, 0, ui_id_offset(&cheat_menu_widgets, 0xA));
    ui_windows_set_count(context, 1);
    group = cheat_menu_widgets;
    ui_box_attach_before(context, 0, group, ui_id_offset(&cheat_menu_widgets, 0xA), 0);
    ui_boxes_set_count(context, 1);
    refresh(&screen->list);
    descriptor = cheat_menu_image_assets;
    screen->first = asset_cache_request(descriptor, -1);
    descriptor += 8;
    gui_element_set_image_index(ui_id_offset(&cheat_menu_widgets, 2), 1);
    gui_image_set_source(ui_id_offset(&cheat_menu_widgets, 2), screen->first);
    screen->second = asset_cache_request(descriptor, -1);
    gui_element_set_image_index(ui_id_offset(&cheat_menu_widgets, 7), 1);
    gui_image_set_source(ui_id_offset(&cheat_menu_widgets, 7), screen->second);
    screen->third = asset_cache_request(descriptor - 0x28, -1);
    gui_element_set_image_index(ui_id_offset(&cheat_menu_widgets, 1), 1);
    gui_image_set_source(ui_id_offset(&cheat_menu_widgets, 1), screen->third);
    screen->count = 7;
    dst = cheat_values_before_menu;
    i = 13;
    src = cheat_values;
    do {
        *dst++ = *src++;
    } while (--i != -1);
}
