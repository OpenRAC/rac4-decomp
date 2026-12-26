#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_00540020(s32);
extern void func_005C1A90(s32, u32);
extern s32 func_L00_005C9F50(s32);
extern void func_L00_0069DC48(s32);
extern s32 func_L00_0069DC90(void);
extern s32 command_menu_first_disabled_widget_offset;
extern s32 command_menu_second_disabled_widget_offset;
extern s32 command_menu_label_text_ids[];
extern s32 command_menu_root_ids[];
extern u8 *match_rules;
extern s32 current_level;

typedef struct {
    u8 enabled;
    u8 pad1[3];
    s32 f4;
    s32 label;
    s32 icon;
    u8 pad10[8];
} CommandMenuSlot;

extern CommandMenuSlot command_menu_entries_short[][4];

/* Fills the player's command menu slots with labels and icons for page 1, 2 or 3, and disables
   and dims the entries that the current mission or settings do not allow. */
void command_menu_set_page(s32 player, s32 page) {
    s32 previous_context;
    s32 screen_index;

    previous_context = func_L00_0069DC90();
    func_L00_0069DC48(player);
    screen_index = func_00540020(player);
    switch (page) {
    case 1:
        command_menu_entries_short[player][1].enabled = page;
        command_menu_entries_short[player][1].f4 = page;
        command_menu_entries_short[player][1].label = func_L00_005C9F50(command_menu_label_text_ids[0]);
        command_menu_entries_short[player][1].icon = 0x759C;
        command_menu_entries_short[player][3].enabled = page;
        command_menu_entries_short[player][3].f4 = 2;
        command_menu_entries_short[player][3].label = func_L00_005C9F50(command_menu_label_text_ids[1]);
        command_menu_entries_short[player][3].icon = 0x7599;
        break;
    case 2:
        command_menu_entries_short[player][1].enabled = 1;
        command_menu_entries_short[player][1].f4 = 1;
        command_menu_entries_short[player][1].label = func_L00_005C9F50(command_menu_label_text_ids[2]);
        command_menu_entries_short[player][1].icon = 0x759A;
        command_menu_entries_short[player][2].enabled = 1;
        command_menu_entries_short[player][2].f4 = page;
        command_menu_entries_short[player][2].label = func_L00_005C9F50(command_menu_label_text_ids[3]);
        command_menu_entries_short[player][2].icon = 0x759B;
        command_menu_entries_short[player][3].enabled = 1;
        command_menu_entries_short[player][3].f4 = 3;
        command_menu_entries_short[player][3].label = func_L00_005C9F50(command_menu_label_text_ids[4]);
        if (match_rules[0x2A] == 1) {
            command_menu_entries_short[player][3].icon = 0x758D;
        } else {
            command_menu_entries_short[player][3].icon = 0x758C;
        }
        command_menu_entries_short[player][0].enabled = 1;
        command_menu_entries_short[player][0].f4 = 4;
        command_menu_entries_short[player][0].label = func_L00_005C9F50(command_menu_label_text_ids[5]);
        command_menu_entries_short[player][0].icon = 0x758E;
        if (match_rules[0xD] == 0 || *(s8 *)(match_rules + 0x23) != 0 || current_level == 0x29 ||
            current_level == 0x3D || current_level == 0x30 || current_level == 0x44) {
            command_menu_entries_short[player][1].enabled = 0;
            func_005C1A90(command_menu_root_ids[screen_index] + command_menu_first_disabled_widget_offset, 0x80505050);
        }
        if (match_rules[0x11] == 0) {
            command_menu_entries_short[player][2].enabled = 0;
            func_005C1A90(command_menu_root_ids[screen_index] + command_menu_second_disabled_widget_offset, 0x80505050);
        }
        break;
    case 3:
        command_menu_entries_short[player][1].enabled = 1;
        command_menu_entries_short[player][1].f4 = 1;
        command_menu_entries_short[player][1].label = func_L00_005C9F50(command_menu_label_text_ids[6]);
        command_menu_entries_short[player][1].icon = 0x7591;
        command_menu_entries_short[player][2].enabled = 1;
        command_menu_entries_short[player][2].f4 = 2;
        command_menu_entries_short[player][2].label = func_L00_005C9F50(command_menu_label_text_ids[7]);
        command_menu_entries_short[player][2].icon = 0x758B;
        command_menu_entries_short[player][3].enabled = 1;
        command_menu_entries_short[player][3].f4 = page;
        command_menu_entries_short[player][3].label = func_L00_005C9F50(command_menu_label_text_ids[8]);
        command_menu_entries_short[player][3].icon = 0x7590;
        command_menu_entries_short[player][0].enabled = 1;
        command_menu_entries_short[player][0].f4 = 4;
        command_menu_entries_short[player][0].label = func_L00_005C9F50(command_menu_label_text_ids[9]);
        ((s32 *)command_menu_entries_short[player])[3] = 0x758F;
        if (*(s8 *)(match_rules + 0x20) != 0) {
            command_menu_entries_short[player][2].enabled = 0;
            func_005C1A90(command_menu_root_ids[screen_index] + command_menu_second_disabled_widget_offset, 0x80505050);
        }
        break;
    }
    func_L00_0069DC48(previous_context);
}
