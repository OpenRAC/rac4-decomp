#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
extern s32 func_00540020(s32);
extern void func_005C16E8(s32, s32);
extern void func_005C1A90(s32, u32);
extern void func_L00_0069D028(s32, s32);
extern void func_L00_0069DC48(s32);
extern s32 func_L00_0069DC90(void);
extern s32 command_menu_root_ids[];
s32 command_menu_button_widget_offsets[4] __attribute__((section(".sdata"))) = {6, 9, 8, 7};
/* Shows one of the four command menu buttons for the player and tints it light gray. */
void command_menu_show_button(s32 player, s32 button) {
    s32 previous_context = func_L00_0069DC90();
    s32 element_id;
    func_L00_0069DC48(player);
    element_id = command_menu_root_ids[func_00540020(player)] + command_menu_button_widget_offsets[button];
    func_005C1A90(element_id, 0x80D0D0D0);
    func_005C16E8(element_id, 1);
    func_L00_0069D028(element_id, 0);
    func_L00_0069DC48(previous_context);
}
