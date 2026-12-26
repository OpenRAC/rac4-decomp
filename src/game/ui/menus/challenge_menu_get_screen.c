#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void challenge_menu_init(void);
extern void challenge_menu_shutdown(void);
extern void challenge_menu_update(void);

s32 challenge_menu_first_screen_initialized = 0;
s32 challenge_menu_second_screen_initialized = 0;
s32 challenge_menu_third_screen_initialized = 0;
s32 challenge_menu_fourth_screen_initialized = 0;
extern u8 challenge_menu_first_screen[];
extern u8 challenge_menu_second_screen[];
extern u8 challenge_menu_third_screen[];
extern u8 challenge_menu_fourth_screen[];
extern WordTable4 challenge_menu_gui_screens;

// On first use register the four blocks `challenge_menu_first_screen`, `challenge_menu_second_screen`, `challenge_menu_third_screen` and
// `challenge_menu_fourth_screen` through `gui_screen_init` (with the callbacks `challenge_menu_init`,
// `challenge_menu_shutdown`, `challenge_menu_update`), each guarded by its own flag, then return word
// index of the table `challenge_menu_gui_screens`.
s32 challenge_menu_get_screen(s32 index) {
    WordTable4 copy;
    if (challenge_menu_first_screen_initialized == 0) {
        gui_screen_init(challenge_menu_first_screen, (void *)challenge_menu_init, (void *)challenge_menu_shutdown,
                      (void *)challenge_menu_update, 0, 0);
        challenge_menu_first_screen_initialized = 1;
    }
    if (challenge_menu_second_screen_initialized == 0) {
        gui_screen_init(challenge_menu_second_screen, (void *)challenge_menu_init, (void *)challenge_menu_shutdown,
                      (void *)challenge_menu_update, 0, 0);
        challenge_menu_second_screen_initialized = 1;
    }
    if (challenge_menu_third_screen_initialized == 0) {
        gui_screen_init(challenge_menu_third_screen, (void *)challenge_menu_init, (void *)challenge_menu_shutdown,
                      (void *)challenge_menu_update, 0, 0);
        challenge_menu_third_screen_initialized = 1;
    }
    if (challenge_menu_fourth_screen_initialized == 0) {
        gui_screen_init(challenge_menu_fourth_screen, (void *)challenge_menu_init, (void *)challenge_menu_shutdown,
                      (void *)challenge_menu_update, 0, 0);
        challenge_menu_fourth_screen_initialized = 1;
    }
    copy = challenge_menu_gui_screens;
    return copy.f0[index];
}
