#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void ui_player_widgets_create_level(void);
extern void ui_widgets_destroy_level(void);
extern void ui_player_widgets_update(void);

s32 ui_player_widgets_first_screen_level_initialized = 0;
s32 ui_player_widgets_second_screen_level_initialized = 0;
s32 ui_player_widgets_third_screen_level_initialized = 0;
s32 ui_player_widgets_fourth_screen_level_initialized = 0;
extern u8 player_widgets_screen_player_one[];
extern u8 player_widgets_screen_player_two[];
extern u8 player_widgets_screen_player_three[];
extern u8 player_widgets_screen_player_four[];
extern WordTable4 ui_player_widgets_screen_table_level;

// On first use register the four blocks `player_widgets_screen_player_one`, `player_widgets_screen_player_two`, `player_widgets_screen_player_three` and
// `player_widgets_screen_player_four` through `gui_screen_init` (with the callbacks `ui_player_widgets_create_level`,
// `ui_widgets_destroy_level`, `ui_player_widgets_update`), each guarded by its own flag, then return word
// index of the table `ui_player_widgets_screen_table_level`.
s32 ui_player_widgets_screen_get_level(s32 index) {
    WordTable4 copy;
    if (ui_player_widgets_first_screen_level_initialized == 0) {
        gui_screen_init(player_widgets_screen_player_one, (void *)ui_player_widgets_create_level, (void *)ui_widgets_destroy_level,
                      (void *)ui_player_widgets_update, 0, 0);
        ui_player_widgets_first_screen_level_initialized = 1;
    }
    if (ui_player_widgets_second_screen_level_initialized == 0) {
        gui_screen_init(player_widgets_screen_player_two, (void *)ui_player_widgets_create_level, (void *)ui_widgets_destroy_level,
                      (void *)ui_player_widgets_update, 0, 0);
        ui_player_widgets_second_screen_level_initialized = 1;
    }
    if (ui_player_widgets_third_screen_level_initialized == 0) {
        gui_screen_init(player_widgets_screen_player_three, (void *)ui_player_widgets_create_level, (void *)ui_widgets_destroy_level,
                      (void *)ui_player_widgets_update, 0, 0);
        ui_player_widgets_third_screen_level_initialized = 1;
    }
    if (ui_player_widgets_fourth_screen_level_initialized == 0) {
        gui_screen_init(player_widgets_screen_player_four, (void *)ui_player_widgets_create_level, (void *)ui_widgets_destroy_level,
                      (void *)ui_player_widgets_update, 0, 0);
        ui_player_widgets_fourth_screen_level_initialized = 1;
    }
    copy = ui_player_widgets_screen_table_level;
    return copy.f0[index];
}
