#include "ui_object.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct State {
    s32 flags;
    u8 pad4[0x6C];
    char text[0x68];
    f32 timer;
    u8 padDC[0x10];
} State;

extern State hud_popups[];
extern char D_003D1518[];

extern s32 gui_context_current_pal(void);
extern s32 libc_sprintf(char *destination, const char *format, ...);
extern s32 gui_element_set_text(s32, const char *);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_color_by_id(s32, u32);

void hud_popup_show_time(s32 id, const char *text, s32 ticks) {
    s32 saved = gui_context_current_pal();
    s32 secs;
    s32 mins;

    gui_context_select_pal(id);
    secs = ticks / 50;
    mins = secs / 60;
    hud_popups[id].flags |= 4;
    hud_popups[id].timer = 2.0f;
    libc_sprintf(hud_popups[id].text, D_003D1518, mins, secs - mins * 60, (ticks - secs * 50) * 2);
    gui_element_set_text(0xE0007, text);
    gui_element_set_visible(0xE0007, 1);
    gui_element_set_color(0xE0007, 0x80D0D0D0);
    gui_element_set_color_by_id(0xE0007, 0x40000000);
    gui_element_set_visible(0xE0008, 1);
    gui_element_set_color(0xE0008, 0x8020F0F0);
    gui_element_set_color_by_id(0xE0008, 0x40000000);
    gui_context_select_pal(saved);
}
