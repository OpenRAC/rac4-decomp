#include "common.h"
#include "names/game.h"

extern u8 D_00171D38[];
extern s32 D_003D9598[];
extern s32 D_2217E0;
extern u8 D_30A4E0[];
extern void func_00497980(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void gui_element_set_text(s32, s32);

/* Toggles byte 0xB3 of D_00171D38 when arg0 is set, then passes a 0x30-byte slot of D_30A4E0 to `gui_element_set_text`. */
void func_004BA338(s32 arg0) {
    if (arg0 != 0) {
        D_00171D38[0xB3] = (u8)(D_00171D38[0xB3] == 0);
        func_00497980(0x10);
    }
    gui_element_set_text(ui_id_offset(&D_2217E0, D_003D9598[0]), (s32)(D_00171D38[0xB3] * 0x30 + D_30A4E0));
}
