/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 is_open;
    u8 pad1[0xF];
    s32 button_count;
    s32 selected_button;
    void (*callback)(s32);
    u8 f1C;
    u8 pad1D[0x13];
    u8 f30;
    u8 pad31[0x1CF];
} MessageBoxState;

typedef struct {
    f32 x;
    f32 y;
} UiPoint;

extern MessageBoxState ui_full_screen_message_box[];
extern MessageBoxState ui_player_message_boxes[];
extern s32 *hero_count_ptr;
extern s32 is_online_game;
extern s32 D_0021EE58;
extern UiPoint ui_message_box_positions[];
extern f32 ui_message_box_widths[];
s32 ui_message_box_large_text = 0;

extern void ui_player_set_lock_owner(s32 i, s32 a, s32 b);
extern s32 sound_play_by_index_ntsc(u32 index, s32 param_a, s32 param_b);
extern s32 sound_update(void);
extern s32 gui_context_current(void);
extern s32 gui_context_select(s32 a);
extern s32 gui_element_set_text_ntsc(s32 handle, u32 value);
extern void ui_message_box_clear_buttons(s32 arg0);
extern const char *text_get(s32 id);
extern void ui_message_box_add_button(s32 arg0, s32 arg1);
extern s32 ui_player_get_layout_ntsc(u32 index);
extern s32 gui_element_set_size_ntsc(u32 id, f32 a, f32 b);
extern s32 gui_element_set_line_height(u32 id, f32 amount);
extern s32 gui_element_get_text_size_ntsc(s32 handle, float *a, float *b);
extern s32 gui_text_box_set_layout(u32 id, s32 mask, s32 enabled);
extern s32 gui_element_set_rect_corners(u32 a0, f32 a1, f32 a2, f32 a3, f32 a4);
extern s32 gui_element_set_position_ntsc(s32 handle, f32 a, f32 b);
extern void ui_window_attach(s32 arg0, s32 arg1, s32 arg2);
extern void ui_window_set_rect_from_element(s32 param_a, s32 param_b, s32 source);
extern void ui_window_show(s32 mode, s32 index);
extern void ui_box_attach_before_ntsc(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void ui_message_box_highlight_button(s32 context, s32 row);
extern void ui_box_set_corners(s32 arg0, s32 arg1, s32 arg2);
extern void ui_box_show(s32 kind, s32 index);
extern void ui_message_box_apply_fade(s32 arg0);

/* Opens a message box for a context (4 is shared) with a text, a button set chosen by number and
   a callback, locks the menus, then sizes and places the box and its buttons. An already open
   box is replaced only when force is set. */
void ui_message_box_open(s32 context, const char *text, void (*callback)(s32), s32 buttons, s32 unused, s32 flag, s32 force, f32 timeout) {
    s32 j;
    MessageBoxState *box;
    s32 base;
    s32 saved;
    s32 layout;
    s32 i;
    s32 button_count;
    f32 sizex;
    f32 sizey;
    f32 half;
    f32 gap;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 clamp;
    f32 w;
    f32 bw;
    f32 bwidth;
    f32 bx0;
    f32 by0;
    f32 bx1;
    f32 width;
    f32 total;
    UiPoint *pos;

    if (context == 4) {
        box = ui_full_screen_message_box;
        for (i = 0; i < *hero_count_ptr; i++) {
            ui_player_set_lock_owner(i, 3, 4);
        }
    } else {
        box = ui_player_message_boxes + context;
        ui_player_set_lock_owner(context, 3, 4);
        if (is_online_game == 0 && D_0021EE58 == 1) {
            ui_player_set_lock_owner(context == 0, 3, 4);
        }
    }
    if (box->is_open == 0 || force != 0) {
        sound_play_by_index_ntsc(0xB, 0, 0);
        sound_update();
        sound_update();
        saved = gui_context_current();
        gui_context_select(context);
        box->callback = callback;
        box->f1C = 0;
        box->is_open = 1;
        gui_element_set_text_ntsc((context << 6) + 0x130004, (u32)text);
        ui_message_box_clear_buttons(context);
        switch (buttons) {
        case 0:
            break;
        case 1:
            box->f1C = 1;
            break;
        case 2:
        case 6:
            ui_message_box_add_button(context, (s32)text_get(0x102D));
            break;
        case 3:
            ui_message_box_add_button(context, (s32)text_get(0x14F1));
            ui_message_box_add_button(context, (s32)text_get(0x14F0));
            break;
        case 5:
            ui_message_box_add_button(context, (s32)text_get(0x1398));
            ui_message_box_add_button(context, (s32)text_get(0x3466));
            ui_message_box_add_button(context, (s32)text_get(0x3641));
            break;
        case 7:
            ui_message_box_add_button(context, (s32)text_get(0x14F0));
            ui_message_box_add_button(context, (s32)text_get(0x14F1));
            break;
        }
        base = context << 6;
        layout = ui_player_get_layout_ntsc(context);
        gui_element_set_size_ntsc(base + 0x130004, ui_message_box_widths[layout], 1.0f);
        switch (ui_message_box_large_text) {
        case 1:
            gui_element_set_line_height(base + 0x130004, 0.048076924f);
            break;
        case 0:
        default:
            gui_element_set_line_height(base + 0x130004, 0.036057692f);
            break;
        }
        ui_message_box_large_text = 0;
        gui_element_get_text_size_ntsc(base + 0x130004, &sizex, &sizey);
        if (sizex < 0.3f) {
            clamp = 0.3f;
        } else {
            clamp = sizex;
        }
        sizex = clamp + 0.01f;
        if (0.0f < timeout) {
            sizey = timeout;
            if (buttons == 6) {
                gui_text_box_set_layout(base + 0x130004, 0, 0);
            } else {
                gui_text_box_set_layout(base + 0x130004, 1, 0);
            }
        } else {
            if (0.15f < sizey) {
                clamp = sizey;
            } else {
                clamp = 0.15f;
            }
            sizey = clamp;
            if (buttons == 6) {
                gui_text_box_set_layout(base + 0x130004, 0, 1);
            } else {
                gui_text_box_set_layout(base + 0x130004, 1, 1);
            }
        }
        half = 0.5f;
        pos = &ui_message_box_positions[ui_player_get_layout_ntsc(context)];
        gap = 0.0133333f;
        top = pos->y - sizey * half;
        top = top < 0.1f ? 0.1f : top;
        bottom = top + sizey;
        left = pos->x - sizex * half;
        right = pos->x + sizex * half;
        gui_element_set_rect_corners(base + 0x130004, left, top, right, bottom);
        button_count = box->button_count;
        if (button_count != 0) {
            if (buttons == 5) {
                width = right - left;
                y0 = bottom + gap;
                w = width - 0.01f;
                w = ui_message_box_widths[layout] < w ? ui_message_box_widths[layout] : w;
                box->selected_button = 2;
                x0 = left;
                y1 = y0 + 0.05f;
                if (w + 0.01f < width) {
                    x0 = left + (width - (w + 0.01f)) * half;
                }
                x1 = x0 + w;
                for (i = button_count - 1; i >= 0; i--) {
                    gui_element_set_rect_corners(base + 0x130005 + i * 2, x0, y0, x1, y1);
                    gui_element_set_position_ntsc(base + 0x130006 + i * 2, (x1 + x0) * 0.5f, (y1 + y0) * 0.5f);
                    y0 += gap + 0.05f;
                    y1 += gap + 0.05f;
                }
                bottom = y0 - gap;
            } else {
                total = (f32)(button_count - 1) * 0.01f;
                box->selected_button = 0;
                bwidth = right - left;
                bx0 = left;
                by0 = bottom + gap + 0.03f;
                bw = (bwidth - total) / (f32)button_count;
                bw = bw < 0.2f ? bw : 0.2f;
                bottom = by0 + 0.05f;
                if (bw * (f32)button_count + total < bwidth) {
                    bx0 = left + (bwidth - (bw * (f32)button_count + total)) * half;
                }
                bx1 = bx0 + bw;
                for (j = 0; j < box->button_count; j++) {
                    gui_element_set_rect_corners(base + 0x130005 + j * 2, bx0, by0, bx1, bottom);
                    gui_element_set_position_ntsc(base + 0x130006 + j * 2, (bx1 + bx0) * half, (bottom + by0) * half);
                    bx0 += bw + 0.01f;
                    bx1 += bw + 0.01f;
                }
            }
        }
        left -= 0.01f;
        top -= gap;
        right += 0.01f;
        bottom += gap;
        gui_element_set_rect_corners(base + 0x130003, left, top, right, bottom);
        ui_window_attach(context, 1, base + 0x130002);
        ui_window_set_rect_from_element(context, 1, base + 0x130003);
        ui_window_show(context, 1);
        if (box->button_count > 0) {
            ui_box_attach_before_ntsc(context, 3, base + 0x130002, base + 0x130003, 0);
            ui_message_box_highlight_button(context, box->selected_button);
            ui_box_set_corners(context, 3, 1);
            ui_box_show(context, 3);
        }
        ui_message_box_apply_fade(context);
        gui_context_select(saved);
    }
    box->f30 = flag;
}
