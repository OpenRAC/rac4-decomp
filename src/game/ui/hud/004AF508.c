/* cflags: -O2 -G8 -Wa,-G0 -Wuninitialized */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 gui_context_current(void);
extern s32 func_00497810(u32);
extern s32 func_00501638(void *, s32, s32);
extern s32 func_00505B70(s32, s32);
extern s32 ui_id_offset(void *, s32);
extern u32 func_004989C0(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 func_004A09E8(s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern s32 gui_element_set_shadow(u32, s32);
extern s32 func_00504E68(s32, u32, s32);
extern s32 gui_element_set_alpha(u32, f32);
extern s32 gui_group_append_element(s32, s32);
extern s32 D_002216B0;
typedef struct {
    u8 bytes_00[0x18];
    s32 value[4][4];
    s32 word_58;
    u8 bytes_5c[8];
} D_003092A0_t;
extern D_003092A0_t dpad_hud_states[];
/* Configures two entries for the selected player and attaches the second. */
s32 func_004AF508(void) {
    s32 player = gui_context_current();
    s32 item;
    s32 parent;
    switch (func_00497810(gui_context_current())) {
    case 0: case 2:
        func_00501638(&D_002216B0, 13, -1);
        dpad_hud_states[player].word_58 = 2;
        break;
    case 1: case 3: case 4:
        func_00501638(&D_002216B0, 14, -1);
        dpad_hud_states[player].word_58 = 0;
        break;
    }
    func_00505B70(6, D_002216B0);
    item = ui_id_offset(&D_002216B0, 6);
    gui_element_set_color(item, func_004989C0(player, 1));
    func_004A09E8(ui_id_offset(&D_002216B0, 100));
    gui_element_set_position(ui_id_offset(&D_002216B0, 100), 0.128f, 0.74f);
    gui_element_set_size(ui_id_offset(&D_002216B0, 100), 1.0f, 1.0f);
    gui_element_set_color(ui_id_offset(&D_002216B0, 100), 0x80D0D0D0u);
    gui_element_set_shadow(ui_id_offset(&D_002216B0, 100), 1);
    func_00504E68(ui_id_offset(&D_002216B0, 100), 3, 2);
    gui_element_set_alpha(ui_id_offset(&D_002216B0, 100), 0.0f);
    parent = D_002216B0;
    return gui_group_append_element(parent, ui_id_offset(&D_002216B0, 100));
}
