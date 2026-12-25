#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct State {
    u8 pad0[12];
    s32 direction;
    f32 phase0, phase1;
    u8 pad18[0x5C];
    s32 first;
    u8 pad78[0x1C];
    s32 second;
} State;
extern u8 quick_select[];
extern s32 D_00221650;
extern s32 gui_context_current(void);
extern s32 func_00498918(s32 selector, s32 mode);
extern u32 func_00498670(f32 *phase, u32 first, f32 step, u32 second);
extern s32 ui_id_offset(s32 *base, s32 offset);
extern s32 gui_element_set_color(s32 handle, u32 color);
extern s32 func_004989C0(s32 context, s32 mode);
/* Pulses the colors of two quick select texts, depending on the menu's direction and counter
   words. */
void func_004A8280(void)
{
    s32 player = gui_context_current();
    State *menu = (State *)((u32)quick_select + (u32)player * 0xB8);
    u32 color = 0x40000000;
    s32 value = menu->direction;
    if (value != 0) {
        u32 target;
        if (value > 0)
            target = func_00498918(0, 1);
        else
            target = func_00498918(1, 1);
        target = (target & 0x00FFFFFF) | 0x40000000;
        color = func_00498670(&menu->phase0, 0x40000000, 0.01f, target);
    }
    gui_element_set_color(ui_id_offset(&D_00221650, 0x2C), color);
    color = 0x80D0D0D0;
    if (menu->first <= 0 && menu->second > 0) {
        u32 target = func_004989C0(player, 0);
        color = func_00498670(&menu->phase1, target, 0.05f, 0x80D0D0D0);
    }
    gui_element_set_color(ui_id_offset(&D_00221650, 0x30), color);
}
