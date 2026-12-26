#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 flags;
    u8 pad[0xCC];
    f32 unkD0;
    u8 pad2[0x18];
} HudPopup;

typedef struct {
    f32 a;
    f32 b;
} Type3D1618;

extern s32 libc_strlen(u8 *);
extern s32 ui_player_get_layout(u32 index);
extern void ui_player_add_flags(s32 arg0, s32 arg1);
extern void ui_player_remove_flags(s32 arg0, s32 arg1);
extern s32 gui_element_get_text_size(s32 handle, float *a, float *b);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_element_set_alpha(u32 id, f32 amount);
extern s32 gui_element_set_size(u32 id, f32 a, f32 b);
extern void gui_context_select(s32 a);
extern s32 gui_context_current(void);

extern f32 hud_popup_widths[];
extern Type3D1618 D_003D1618[];
extern HudPopup hud_popups[];

/* Shows a message popup for a player, sizing the box to the text. Text holding control codes
   0x10 or 0x12 gets a different duration and takes lock 0x40. */
void hud_popup_show_message(s32 player, u8 *text) {
    f32 size[2];
    s32 previous;
    s32 has_codes;
    s32 len;
    s32 i;
    u8 c;

    previous = gui_context_current();
    gui_context_select(player);
    if (text != 0) {
        has_codes = 0;
        len = libc_strlen(text);
        for (i = 0; i < len; i++) {
            c = text[i];
            if (c == 0x12 || c == 0x10) {
                has_codes = 1;
                break;
            }
        }
        if (has_codes) {
            hud_popups[player].unkD0 = D_003D1618[ui_player_get_layout(player)].a;
            ui_player_add_flags(player, 0x40);
        } else {
            hud_popups[player].unkD0 = D_003D1618[ui_player_get_layout(player)].b;
            ui_player_remove_flags(player, 0x40);
        }
        size[1] = size[0] = 0.0f;
        hud_popups[player].flags |= 1;
        gui_element_set_text(0xE0001, 0);
        gui_element_set_text(0xE0001, (const char *)text);
        gui_element_get_text_size(0xE0001, &size[0], &size[1]);
        gui_element_set_size(0xE0001, hud_popup_widths[ui_player_get_layout(player)], size[1]);
        gui_element_set_size(0xE0002, size[0] + 0.045f, size[1] + 0.03f);
        gui_element_set_size(0xE0003, size[0] + 0.045f, size[1] + 0.03f);
        gui_element_set_alpha(0xE0002, 1.0f);
        gui_element_set_alpha(0xE0001, 1.0f);
        gui_element_set_alpha(0xE0003, 1.0f);
    }
    gui_context_select(previous);
}
