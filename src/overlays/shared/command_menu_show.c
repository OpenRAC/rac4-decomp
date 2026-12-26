#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern s32 func_00540020(s32);
extern s32 func_L00_0069D028(s32, s32);
extern s32 func_L00_0069DC48(s32);
extern s32 func_L00_0069DC90(void);
extern void command_menu_flash_clear(s32);
extern void command_menu_set_open(s32, s32);
extern s32 command_menu_entry_is_empty(s32, s32);
extern s32 command_menu_root_ids[];
s32 command_menu_button_widget_offsets[4] __attribute__((section(".sdata"))) = {6, 9, 8, 7};
// Switch context to arg0, show its base entry and each of four sub-entries (hidden when `command_menu_entry_is_empty` is set), then restore.
void command_menu_show(s32 arg0) {
    s32 old = func_L00_0069DC90();
    s32 idx;
    s32 i;
    func_L00_0069DC48(arg0);
    idx = func_00540020(arg0);
    func_L00_0069D028(command_menu_root_ids[idx], 1);
    for (i = 0; i < 4; i++) {
        func_L00_0069D028(command_menu_root_ids[idx] + command_menu_button_widget_offsets[i], command_menu_entry_is_empty(arg0, i) == 0);
    }
    command_menu_flash_clear(arg0);
    command_menu_set_open(arg0, 1);
    func_L00_0069DC48(old);
}
