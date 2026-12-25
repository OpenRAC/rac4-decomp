#include "ee_color.h"
#include "names/pal/game.h"
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; } Type1;

extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 func_005063C0(s32 handle, u32 value);
extern s32 gui_context_current(void);
extern u8 D_3D93E8[];
extern s32 D_00221890;
extern Type1 D_30A260[];

/* Colors the two elements of the current player's selected options tab: bright when the tab is
   enabled, dimmer otherwise. */
void func_004B9818(void) {
    s32 k;
    u32 color;

    color = (ee_rgb(0x40, 0x40, 0x40) | ee_alpha(0x80));
    k = D_30A260[gui_context_current()].f4;
    if (*((k * 0x14) + D_3D93E8) != 0) {
        color = (ee_rgb(0x80, 0x80, 0x80) | ee_alpha(0x80));
    }
    func_005063C0(ui_id_offset(&D_00221890, *(s32 *)(D_3D93E8 + k * 0x14 + 8)), color);
    func_005063C0(ui_id_offset(&D_00221890, *(s32 *)(D_3D93E8 + k * 0x14 + 0xC)), color);
}
