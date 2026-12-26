#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern s32 func_00540020(s32);
extern void func_L00_0069D028(s32, s32);
extern s32 func_L00_0069DC48(s32);
extern s32 func_L00_0069DC90(void);
extern void command_menu_set_open(s32, s32);
extern s32 command_menu_root_ids[];
s32 command_menu_button_widget_offsets[4] __attribute__((section(".sdata"))) = {6, 9, 8, 7};
static inline s32 push_ctx(s32 c) {
    s32 old = func_L00_0069DC90();
    func_L00_0069DC48(c);
    return old;
}
/* Hides the player's four-button command menu (probably the D-pad menu): the root element,
   element 0xA0001 and the four buttons, then clears its state. */
void command_menu_hide(s32 player) {
    s32 previous_context = push_ctx(player);
    s32 screen_index;
    s32 i;
    screen_index = func_00540020(player);
    func_L00_0069D028(command_menu_root_ids[screen_index], 0);
    func_L00_0069D028(0xA0001, 0);
    for (i = 0; i < 4; i++) {
        func_L00_0069D028(command_menu_root_ids[screen_index] + command_menu_button_widget_offsets[i], 0);
    }
    command_menu_set_open(player, 0);
    func_L00_0069DC48(previous_context);
}
