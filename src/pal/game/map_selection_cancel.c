#include "ui_object.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad[0x158];
    s32 a;
    s32 b;
    s32 c;
    s32 pad2;
    s32 d;
    s32 pad3;
} Slot;

extern s32 map_selection_is_active(void);
extern s32 gui_context_current_pal(void);
extern void gui_element_set_visible(s32, s32);
extern void ui_state_set(void *, s32);
extern Slot map_views[];

// When `map_selection_is_active` returns non-zero, keeps `gui_context_current_pal`()'s value, calls `gui_context_select_pal`(arg0),
// resets four words of entry arg0 of `map_views` (0x170 bytes each), calls `gui_element_set_visible` with
// 0x7000B, 0x7000C, 0x70009 and 0x7000A, calls `ui_state_set` on the entry with 7 and calls
// `gui_context_select_pal` with the kept value.
void map_selection_cancel(s32 arg0) {
    if (map_selection_is_active() != 0) {
        s32 saved = gui_context_current_pal();
        gui_context_select_pal(arg0);
        map_views[arg0].a = -1;
        map_views[arg0].b = 0;
        map_views[arg0].c = 0;
        map_views[arg0].d = 0;
        gui_element_set_visible(0x7000B, 0);
        gui_element_set_visible(0x7000C, 0);
        gui_element_set_visible(0x70009, 0);
        gui_element_set_visible(0x7000A, 0);
        ui_state_set(&map_views[arg0], 7);
        gui_context_select_pal(saved);
    }
}
