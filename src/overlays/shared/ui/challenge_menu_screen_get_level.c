#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void challenge_menu_init(void);
extern void challenge_menu_shutdown(void);
extern void challenge_menu_update(void);

s32 challenge_menu_screen_first_initialized_l00 = 0;
s32 challenge_menu_screen_second_initialized_l00 = 0;
s32 challenge_menu_screen_third_initialized_l00 = 0;
s32 challenge_menu_screen_fourth_initialized_l00 = 0;
extern u8 challenge_menu_screen_first_view[];
extern u8 challenge_menu_screen_second_view[];
extern u8 challenge_menu_screen_third_view[];
extern u8 challenge_menu_screen_fourth_view[];
extern WordTable4 challenge_menu_screen_table_level;

// On first use register the four blocks `challenge_menu_screen_first_view`, `challenge_menu_screen_second_view`, `challenge_menu_screen_third_view` and
// `challenge_menu_screen_fourth_view` through `gui_screen_init` (with the callbacks `challenge_menu_init`,
// `challenge_menu_shutdown`, `challenge_menu_update`), each guarded by its own flag, then return word
// index of the table `challenge_menu_screen_table_level`.
s32 challenge_menu_screen_get_level(s32 index) {
    WordTable4 copy;
    if (challenge_menu_screen_first_initialized_l00 == 0) {
        gui_screen_init(challenge_menu_screen_first_view, (void *)challenge_menu_init, (void *)challenge_menu_shutdown,
                      (void *)challenge_menu_update, 0, 0);
        challenge_menu_screen_first_initialized_l00 = 1;
    }
    if (challenge_menu_screen_second_initialized_l00 == 0) {
        gui_screen_init(challenge_menu_screen_second_view, (void *)challenge_menu_init, (void *)challenge_menu_shutdown,
                      (void *)challenge_menu_update, 0, 0);
        challenge_menu_screen_second_initialized_l00 = 1;
    }
    if (challenge_menu_screen_third_initialized_l00 == 0) {
        gui_screen_init(challenge_menu_screen_third_view, (void *)challenge_menu_init, (void *)challenge_menu_shutdown,
                      (void *)challenge_menu_update, 0, 0);
        challenge_menu_screen_third_initialized_l00 = 1;
    }
    if (challenge_menu_screen_fourth_initialized_l00 == 0) {
        gui_screen_init(challenge_menu_screen_fourth_view, (void *)challenge_menu_init, (void *)challenge_menu_shutdown,
                      (void *)challenge_menu_update, 0, 0);
        challenge_menu_screen_fourth_initialized_l00 = 1;
    }
    copy = challenge_menu_screen_table_level;
    return copy.f0[index];
}
