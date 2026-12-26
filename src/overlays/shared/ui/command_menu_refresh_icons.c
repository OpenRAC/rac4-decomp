#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 icon;
    s32 f10;
    s32 f14;
} CommandMenuIconEntry;
extern s32 func_00540020(s32);
extern void func_005C1C60(s32, s32);
extern s32 func_L00_0069DC48(s32);
extern s32 func_L00_0069DC90(void);
extern s32 command_menu_entry_is_empty(s32, s32);
extern CommandMenuIconEntry command_menu_entries[][4];
extern s32 command_menu_root_ids[];
s32 command_menu_button_widget_offsets[4] __attribute__((section(".sdata"))) = {6, 9, 8, 7};
/* Sets the icon on each of the player's four command menu buttons for which the slot check
   returns 0. */
void command_menu_refresh_icons(s32 player) {
    s32 i;
    s32 *root_id;
    s32 previous_context;
    previous_context = func_L00_0069DC90();
    func_L00_0069DC48(player);
    root_id = &command_menu_root_ids[func_00540020(player)];
    for (i = 0; i < 4; i++) {
        if (command_menu_entry_is_empty(player, i) == 0) {
            func_005C1C60(*root_id + command_menu_button_widget_offsets[i], command_menu_entries[player][i].icon);
        }
    }
    func_L00_0069DC48(previous_context);
}
