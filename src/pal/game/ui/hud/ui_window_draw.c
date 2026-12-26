#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    f32 blend;
    f32 delta_x;
    f32 delta_y;
    f32 delta_width;
    f32 delta_height;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    u8 pad24[4];
    f32 top_left_fade;
    u8 pad2C[4];
    f32 bottom_right_fade;
    u8 visible;
    u8 pad35[3];
    f32 fade;
} UiWindow;

typedef struct {
    UiWindow e[8];
    u8 pad[0x20];
} UiWindowContext;

extern UiWindow ui_full_screen_windows[];
extern UiWindowContext ui_player_windows[];

extern s32 gui_context_current(void);
extern s32 gui_context_select(s32 a);
extern s32 gui_element_set_visible(s32 handle, s32 enabled);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 gui_element_set_size(s32 handle, f32 a, f32 b);
extern s32 gui_element_set_rect_corners(u32 a0, f32 a1, f32 a2, f32 a3, f32 a4);
extern s32 gui_element_set_corner_colors(u32 id, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* Handle of the first element of a slot. */
static inline s32 slot_handle(s32 slot)
{
    return slot * 256 + 0x110001;
}

/* Handle of element part of slot in group index. */
static inline s32 element_handle(s32 index, s32 slot, s32 part)
{
    return index * 4096 + slot_handle(slot) + part;
}

/* Shows and lays out the GUI elements of a window while its fade is positive: background, border
   lines, and the optional top-left and bottom-right corner decorations. */
void ui_window_draw(s32 context, s32 window_index)
{
    UiWindow *window;
    s32 saved;
    s32 alpha;
    f32 t;
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    f32 top;
    f32 left;
    f32 right;
    f32 bottom;

    if (context == 4) {
        window = &ui_full_screen_windows[window_index];
    } else {
        UiWindowContext *row = &ui_player_windows[context];

        window = &row->e[window_index];
    }
    saved = gui_context_current();
    gui_context_select(context);
    gui_element_set_visible(element_handle(context, window_index, 1), window->fade > 0.0f);
    if (window->fade > 0.0f) {
        t = window->blend;
        x = window->x + window->delta_x * t;
        y = window->y + window->delta_y * t;
        w = window->width + window->delta_width * t + 0.015f;
        h = window->height + window->delta_height * t + 0.015f * 1.33333f;
        alpha = (s32)(window->fade * 112.0f) << 24;
        left = x - w * 0.5f;
        top = y - h * 0.5f;
        right = x + w * 0.5f;
        bottom = y + h * 0.5f;
        gui_element_set_corner_colors(element_handle(context, window_index, 8), alpha | 0x606060, alpha | 0x505050, alpha | 0x404040,
                      alpha | 0x303030);
        gui_element_set_position(element_handle(context, window_index, 2), x, y);
        gui_element_set_size(element_handle(context, window_index, 2), w, h);
        gui_element_set_rect_corners(element_handle(context, window_index, 8), 0.0f, 0.0f, w, h);
        gui_element_set_size(element_handle(context, window_index, 11), 0.005f, h - 0.03f * 1.33333f);
        gui_element_set_position(element_handle(context, window_index, 11), left, y + (1.0f - window->fade));
        gui_element_set_size(element_handle(context, window_index, 12), 0.005f, h - 0.03f * 1.33333f);
        gui_element_set_position(element_handle(context, window_index, 12), right, y - (1.0f - window->fade));
        gui_element_set_size(element_handle(context, window_index, 9), w - 0.03f, 0.005f * 1.33333f);
        gui_element_set_position(element_handle(context, window_index, 9), x + (1.0f - window->fade), top);
        gui_element_set_size(element_handle(context, window_index, 10), w - 0.03f, 0.005f * 1.33333f);
        gui_element_set_position(element_handle(context, window_index, 10), x - (1.0f - window->fade), bottom);
        gui_element_set_position(element_handle(context, window_index, 4), 0.0f, 0.0f);
        gui_element_set_position(element_handle(context, window_index, 5), w, 0.0f);
        gui_element_set_position(element_handle(context, window_index, 6), 0.0f, h);
        gui_element_set_position(element_handle(context, window_index, 7), w, h);
        if (window->top_left_fade != 0.0f) {
            f32 ax;
            f32 ay;
            f32 d;

            d = (1.0f - window->fade * window->top_left_fade) * 0.5f;
            ax = left - d;
            ay = top - d * 1.33333f;
            gui_element_set_visible(element_handle(context, window_index, 17), 1);
            gui_element_set_position(element_handle(context, window_index, 17), ax, ay);
            gui_element_set_visible(element_handle(context, window_index, 13), 1);
            gui_element_set_rect_corners(element_handle(context, window_index, 13), ax + 0.16f, ay - 0.015f, (ax + w) - 0.075f,
                          (ay - 0.015f) + 0.002f * 1.33333f);
            gui_element_set_visible(element_handle(context, window_index, 15), 1);
            gui_element_set_rect_corners(element_handle(context, window_index, 15), ax - 0.012f, ay + 0.195f, (ax - 0.012f) + 0.002f, (ay + h) - 0.075f);
        } else {
            gui_element_set_visible(element_handle(context, window_index, 17), 0);
            gui_element_set_visible(element_handle(context, window_index, 13), 0);
            gui_element_set_visible(element_handle(context, window_index, 15), 0);
        }
        if (window->bottom_right_fade != 0.0f) {
            f32 ax;
            f32 ay;
            f32 d;

            d = (1.0f - window->fade * window->bottom_right_fade) * 0.5f;
            ax = right + d;
            ay = bottom + d * 1.33333f;
            gui_element_set_visible(element_handle(context, window_index, 50), 1);
            gui_element_set_position(element_handle(context, window_index, 50), ax, ay);
            gui_element_set_visible(element_handle(context, window_index, 14), 1);
            gui_element_set_rect_corners(element_handle(context, window_index, 14), (ax - w) + 0.075f, (ay + 0.015f) - 0.002f * 1.33333f,
                          ax - 0.16f, ay + 0.015f);
            gui_element_set_visible(element_handle(context, window_index, 16), 1);
            gui_element_set_rect_corners(element_handle(context, window_index, 16), (ax + 0.012f) - 0.002f, (ay - h) + 0.075f, ax + 0.012f, ay - 0.195f);
        } else {
            gui_element_set_visible(element_handle(context, window_index, 50), 0);
            gui_element_set_visible(element_handle(context, window_index, 14), 0);
            gui_element_set_visible(element_handle(context, window_index, 16), 0);
        }
    }
    gui_context_select(saved);
}
