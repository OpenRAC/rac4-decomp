#include "common.h"
#include "names/game.h"

extern void gui_element_table_clear(u8 *p);
extern void gui_page_clear_screens(u8 **a0);
extern void gui_page_clear_root_slots(u8 **a0);
extern void gui_page_clear_timelines(u8 **a0);
extern void gui_page_reset_transform(u8 **a0);

// Calls `gui_element_table_clear` on the 0x1CC sub-block, runs four passes over the same object, then stores -1 at word 0x1C4.
void gui_page_reset(u8 **arg0) {
    gui_element_table_clear(*arg0 + 0x1CC);
    gui_page_clear_screens(arg0);
    gui_page_clear_root_slots(arg0);
    gui_page_clear_timelines(arg0);
    gui_page_reset_transform(arg0);
    *(s32 *)(*arg0 + 0x1C4) = -1;
}
