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
    u8 pad24[0x10];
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

// Retarget the slot of a player's table: from its current blended position when it is active,
// otherwise jump straight to the target.
void ui_window_set_rect(s32 player, s32 index, f32 x, f32 y, f32 z, f32 w) {
    s32 saved;
    UiWindow *e;
    UiWindowContext *row;
    f32 t;
    saved = gui_context_current();
    gui_context_select(player);
    if (player == 4) {
        e = &ui_full_screen_windows[index];
    } else {
        row = &ui_player_windows[player];
        e = &row->e[index];
    }
    if (e->visible != 0 || e->fade != 0.0f) {
        t = e->blend;
        e->x += e->delta_x * t;
        e->y += e->delta_y * t;
        e->width += e->delta_width * t;
        e->height += e->delta_height * t;
        e->blend = 0.0f;
        e->delta_x = x - e->x;
        e->delta_y = y - e->y;
        e->delta_width = z - e->width;
        e->delta_height = w - e->height;
    } else {
        e->blend = 1.0f;
        e->y = y;
        e->width = z;
        e->height = w;
        e->delta_x = 0.0f;
        e->delta_y = 0.0f;
        e->delta_width = 0.0f;
        e->delta_height = 0.0f;
        e->x = x;
    }
    gui_context_select(saved);
}
