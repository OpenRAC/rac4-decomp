#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern s32 func_004DAC28(s32, s32, f32);
extern s32 func_00540020(s32);
extern void func_005C19A0(s32, s32);
extern void func_005C1A90(s32, u32);
extern void gui_element_set_position_mp_menu(s32, f32, f32);
extern s32 gui_element_set_color_by_id_level(s32 handle, u32 value);
extern s32 func_L00_0069D028(s32, s32);
extern void func_L00_0069DC48(s32);
extern s32 func_L00_0069DC90(void);
extern f32 mp_font_scale_x_l41;
extern f32 mp_layout_to_pixel_x_l41;
extern f32 command_menu_press_label_heights[];
extern f32 command_menu_press_label_scales[];
extern u8 command_menu_entries_short[];
f32 command_menu_press_amounts[2] = { 0.0f, 0.0f };

/* Presses a command menu button: starts the player's 4.0 timer, flags the slot and shows its
   label on element 0xA0001, sized to the text width. */
void command_menu_press_button(s32 player, s32 button) {
    f32 width;
    f32 f0;
    f32 f1;
    f32 text_width;
    s32 slot_offset;
    s32 screen_index;
    s32 previous_context;
    s32 label;
    u8 *slot;

    width = 0.15f;
    previous_context = func_L00_0069DC90();
    func_L00_0069DC48(player);
    screen_index = func_00540020(player);
    slot_offset = button * 0x18 + player * 0x60;
    command_menu_press_amounts[player] = 4.0f;
    slot = (u8 *)command_menu_entries_short + slot_offset;
    slot[0x14] = 1;
    func_L00_0069D028(0xA0001, 1);
    func_005C19A0(0xA0001, *(s32 *)(command_menu_entries_short + 8 + slot_offset));
    label = *(s32 *)(command_menu_entries_short + 8 + slot_offset);
    f1 = command_menu_press_label_scales[screen_index];
    if (label != 0 && f1 != 0.0f) {
        text_width = (f32)func_004DAC28(label, -1, f1 * mp_font_scale_x_l41) / mp_layout_to_pixel_x_l41;
    } else {
        text_width = 0.0f;
    }
    f0 = text_width * 0.5f + 0.03f;
    if (width < f0) {
        width = f0;
    }
    gui_element_set_position_mp_menu(0xA0001, width, command_menu_press_label_heights[screen_index] + 0.055f);
    func_005C1A90(0xA0001, 0x80D0D0D0);
    gui_element_set_color_by_id_level(0xA0001, 0x40000000);
    func_L00_0069DC48(previous_context);
}
