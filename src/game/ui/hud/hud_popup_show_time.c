#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 func_005049B8(s32 handle, u32 value);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_context_select(s32 a);
extern s32 gui_context_current(void);
extern s8 D_003D14A8[];
extern u8 D_307B58[];

/* Shows a player's time popup with a label and a time given in 60ths of a second, formatted as
   minutes, seconds and hundredths, for 2 seconds. */
void hud_popup_show_time(s32 player, s32 label, s32 ticks) {
    s32 previous;
    s32 offset;
    s32 total_seconds;
    s32 frames;
    s32 minutes;
    s32 seconds;

    previous = gui_context_current();
    gui_context_select(player);
    offset = player * 0xEC;
    *(s32 *)(D_307B58 + offset) |= 4;
    *(f32 *)(D_307B58 + offset + 0xD8) = 2.0f;
    total_seconds = ticks / 60;
    frames = ticks - total_seconds * 60;
    minutes = total_seconds / 60;
    seconds = total_seconds - minutes * 60;
    libc_sprintf((s8 *)(D_307B58 + offset + 0x70), D_003D14A8, minutes, seconds, (frames * 100) / 60);
    gui_element_set_text(0xE0007, label);
    gui_element_set_visible(0xE0007, 1);
    gui_element_set_color(0xE0007, 0x80D0D0D0);
    func_005049B8(0xE0007, 0x40000000);
    gui_element_set_visible(0xE0008, 1);
    gui_element_set_color(0xE0008, 0x8020F0F0);
    func_005049B8(0xE0008, 0x40000000);
    gui_context_select(previous);
}
