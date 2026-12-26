#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    void (*action)(u32);
    s32 f10;
    s32 f14;
} DifficultyMenuRow;

typedef struct {
    s32 f0;
    s32 selected_row;
    s32 flags;
    s32 fC;
    void (*cancel_callback)(u32);
    s32 f14;
    s32 f18;
} DifficultyMenuScreen;

extern void ui_player_set_lock_owner(s32, s32, s32);
extern s32 index_step_previous(s32 *, s32, s32 (*)(s32));
extern s32 index_step_next(s32 *, s32, s32 (*)(s32));
extern s32 ui_take_menu_button(s32);
extern s32 difficulty_menu_row_is_allowed(s32);
extern void difficulty_menu_gray_row(s32);
extern void difficulty_menu_highlight_row(s32);
extern void sound_update(void);
extern s32 sound_play_by_index(u32, s32, s32);
extern s32 gui_context_current(void);
extern DifficultyMenuRow difficulty_menu_entries[];
extern DifficultyMenuScreen difficulty_menu_screens[];

/* Handles the buttons on the difficulty screen: confirm runs the selected row's action, cancel
   calls the callback with -1, up and down move among the allowed rows. */
void difficulty_menu_handle_input(void) {
    s32 result = 0;
    s32 i = gui_context_current();
    DifficultyMenuScreen *e = &difficulty_menu_screens[i];

    ui_player_set_lock_owner(i, 3, 4);
    switch (ui_take_menu_button(4)) {
    case 1:
        {
            s32 idx = e->selected_row;
            if (idx >= 0) {
                ((DifficultyMenuRow *)(idx * 0x18 + (u8 *)difficulty_menu_entries))->action(0xFFFFFFFF);
            }
        }
        break;
    case 2:
        e->cancel_callback(0xFFFFFFFF);
        break;
    case 5:
        if (e->selected_row >= 0) {
            difficulty_menu_gray_row(e->selected_row);
            result = index_step_previous(&e->selected_row, 5, difficulty_menu_row_is_allowed);
        }
        break;
    case 6:
        if (e->selected_row >= 0) {
            difficulty_menu_gray_row(e->selected_row);
            result = index_step_next(&e->selected_row, 5, difficulty_menu_row_is_allowed);
        }
        break;
    }
    if (result != 0) {
        difficulty_menu_highlight_row(e->selected_row);
        e->flags |= 1;
        sound_play_by_index(0x12, 0, 0);
        sound_update();
    }
}
