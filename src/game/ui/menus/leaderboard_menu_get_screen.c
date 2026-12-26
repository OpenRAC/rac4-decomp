#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void leaderboard_menu_init(void);
extern void leaderboard_menu_shutdown(void);
extern void leaderboard_menu_update(void);

s32 leaderboard_menu_screen_first_initialized = 0;
s32 leaderboard_menu_screen_second_initialized = 0;
s32 leaderboard_menu_screen_third_initialized = 0;
s32 leaderboard_menu_screen_fourth_initialized = 0;
extern u8 leaderboard_menu_first_screen[];
extern u8 leaderboard_menu_second_screen[];
extern u8 leaderboard_menu_third_screen[];
extern u8 leaderboard_menu_fourth_screen[];
extern WordTable4 leaderboard_menu_screen_table;

// On first use register the four blocks `leaderboard_menu_first_screen`, `leaderboard_menu_second_screen`, `leaderboard_menu_third_screen` and
// `leaderboard_menu_fourth_screen` through `gui_screen_init` (with the callbacks `leaderboard_menu_init`,
// `leaderboard_menu_shutdown`, `leaderboard_menu_update`), each guarded by its own flag, then return word
// index of the table `leaderboard_menu_screen_table`.
s32 leaderboard_menu_get_screen(s32 index) {
    WordTable4 copy;
    if (leaderboard_menu_screen_first_initialized == 0) {
        gui_screen_init(leaderboard_menu_first_screen, (void *)leaderboard_menu_init, (void *)leaderboard_menu_shutdown,
                      (void *)leaderboard_menu_update, 0, 0);
        leaderboard_menu_screen_first_initialized = 1;
    }
    if (leaderboard_menu_screen_second_initialized == 0) {
        gui_screen_init(leaderboard_menu_second_screen, (void *)leaderboard_menu_init, (void *)leaderboard_menu_shutdown,
                      (void *)leaderboard_menu_update, 0, 0);
        leaderboard_menu_screen_second_initialized = 1;
    }
    if (leaderboard_menu_screen_third_initialized == 0) {
        gui_screen_init(leaderboard_menu_third_screen, (void *)leaderboard_menu_init, (void *)leaderboard_menu_shutdown,
                      (void *)leaderboard_menu_update, 0, 0);
        leaderboard_menu_screen_third_initialized = 1;
    }
    if (leaderboard_menu_screen_fourth_initialized == 0) {
        gui_screen_init(leaderboard_menu_fourth_screen, (void *)leaderboard_menu_init, (void *)leaderboard_menu_shutdown,
                      (void *)leaderboard_menu_update, 0, 0);
        leaderboard_menu_screen_fourth_initialized = 1;
    }
    copy = leaderboard_menu_screen_table;
    return copy.f0[index];
}
