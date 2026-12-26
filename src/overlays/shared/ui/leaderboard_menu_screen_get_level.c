#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void leaderboard_menu_init(void);
extern void leaderboard_menu_shutdown(void);
extern void leaderboard_menu_update(void);

s32 leaderboard_menu_screen_first_initialized_l00 = 0;
s32 leaderboard_menu_screen_second_initialized_l00 = 0;
s32 leaderboard_menu_screen_third_initialized_l00 = 0;
s32 leaderboard_menu_screen_fourth_initialized_l00 = 0;
extern u8 leaderboard_menu_screen_first_view[];
extern u8 leaderboard_menu_screen_second_view[];
extern u8 leaderboard_menu_screen_third_view[];
extern u8 leaderboard_menu_screen_fourth_view[];
extern WordTable4 leaderboard_menu_screen_table_level;

// On first use register the four blocks `leaderboard_menu_screen_first_view`, `leaderboard_menu_screen_second_view`, `leaderboard_menu_screen_third_view` and
// `leaderboard_menu_screen_fourth_view` through `gui_screen_init` (with the callbacks `leaderboard_menu_init`,
// `leaderboard_menu_shutdown`, `leaderboard_menu_update`), each guarded by its own flag, then return word
// index of the table `leaderboard_menu_screen_table_level`.
s32 leaderboard_menu_screen_get_level(s32 index) {
    WordTable4 copy;
    if (leaderboard_menu_screen_first_initialized_l00 == 0) {
        gui_screen_init(leaderboard_menu_screen_first_view, (void *)leaderboard_menu_init, (void *)leaderboard_menu_shutdown,
                      (void *)leaderboard_menu_update, 0, 0);
        leaderboard_menu_screen_first_initialized_l00 = 1;
    }
    if (leaderboard_menu_screen_second_initialized_l00 == 0) {
        gui_screen_init(leaderboard_menu_screen_second_view, (void *)leaderboard_menu_init, (void *)leaderboard_menu_shutdown,
                      (void *)leaderboard_menu_update, 0, 0);
        leaderboard_menu_screen_second_initialized_l00 = 1;
    }
    if (leaderboard_menu_screen_third_initialized_l00 == 0) {
        gui_screen_init(leaderboard_menu_screen_third_view, (void *)leaderboard_menu_init, (void *)leaderboard_menu_shutdown,
                      (void *)leaderboard_menu_update, 0, 0);
        leaderboard_menu_screen_third_initialized_l00 = 1;
    }
    if (leaderboard_menu_screen_fourth_initialized_l00 == 0) {
        gui_screen_init(leaderboard_menu_screen_fourth_view, (void *)leaderboard_menu_init, (void *)leaderboard_menu_shutdown,
                      (void *)leaderboard_menu_update, 0, 0);
        leaderboard_menu_screen_fourth_initialized_l00 = 1;
    }
    copy = leaderboard_menu_screen_table_level;
    return copy.f0[index];
}
