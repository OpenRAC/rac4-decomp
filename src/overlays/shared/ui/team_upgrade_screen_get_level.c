#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void team_upgrade_create_ui_level(void);
extern void team_upgrade_screen_close(void);
extern void func_L00_00637868(void);

s32 team_upgrade_first_screen_level_initialized = 0;
s32 team_upgrade_second_screen_level_initialized = 0;
s32 team_upgrade_third_screen_level_initialized = 0;
s32 team_upgrade_fourth_screen_level_initialized = 0;
extern u8 team_upgrade_screen_player_one[];
extern u8 team_upgrade_screen_player_two[];
extern u8 team_upgrade_screen_player_three[];
extern u8 team_upgrade_screen_player_four[];
extern WordTable4 team_upgrade_screen_table_level;

// On first use register the four blocks `team_upgrade_screen_player_one`, `team_upgrade_screen_player_two`, `team_upgrade_screen_player_three` and
// `team_upgrade_screen_player_four` through `gui_screen_init` (with the callbacks `team_upgrade_create_ui_level`,
// `team_upgrade_screen_close`, func_L00_00637868), each guarded by its own flag, then return word
// index of the table `team_upgrade_screen_table_level`.
s32 team_upgrade_screen_get_level(s32 index) {
    WordTable4 copy;
    if (team_upgrade_first_screen_level_initialized == 0) {
        gui_screen_init(team_upgrade_screen_player_one, (void *)team_upgrade_create_ui_level, (void *)team_upgrade_screen_close,
                      (void *)func_L00_00637868, 0, 0);
        team_upgrade_first_screen_level_initialized = 1;
    }
    if (team_upgrade_second_screen_level_initialized == 0) {
        gui_screen_init(team_upgrade_screen_player_two, (void *)team_upgrade_create_ui_level, (void *)team_upgrade_screen_close,
                      (void *)func_L00_00637868, 0, 0);
        team_upgrade_second_screen_level_initialized = 1;
    }
    if (team_upgrade_third_screen_level_initialized == 0) {
        gui_screen_init(team_upgrade_screen_player_three, (void *)team_upgrade_create_ui_level, (void *)team_upgrade_screen_close,
                      (void *)func_L00_00637868, 0, 0);
        team_upgrade_third_screen_level_initialized = 1;
    }
    if (team_upgrade_fourth_screen_level_initialized == 0) {
        gui_screen_init(team_upgrade_screen_player_four, (void *)team_upgrade_create_ui_level, (void *)team_upgrade_screen_close,
                      (void *)func_L00_00637868, 0, 0);
        team_upgrade_fourth_screen_level_initialized = 1;
    }
    copy = team_upgrade_screen_table_level;
    return copy.f0[index];
}
