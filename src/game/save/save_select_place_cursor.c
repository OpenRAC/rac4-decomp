#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern s32 ui_id_offset(s32 *, s32);
extern void ui_box_set_rect_from_element(s32, s32, s32, s32);
typedef struct SaveSlotWidget {
    char pad[0x14];
    s32 handle;
    char pad18[8];
} SaveSlotWidget;
extern SaveSlotWidget save_select_slot_widgets[];
extern s32 save_select_gui;

/* Apply the selected record's handle to the current slot. */
void save_select_place_cursor(s32 index)
{
    s32 slot = gui_context_current();
    s32 handle = ui_id_offset(&save_select_gui, save_select_slot_widgets[index].handle);
    ui_box_set_rect_from_element(slot, 0, handle, 0);
}
