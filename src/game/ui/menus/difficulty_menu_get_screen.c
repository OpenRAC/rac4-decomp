#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void difficulty_menu_init(void);
extern void difficulty_menu_shutdown(void);
extern void difficulty_menu_update(void);

s32 difficulty_menu_screen_first_initialized = 0;
s32 difficulty_menu_screen_second_initialized = 0;
s32 difficulty_menu_screen_third_initialized = 0;
s32 difficulty_menu_screen_fourth_initialized = 0;
extern u8 difficulty_menu_first_screen[];
extern u8 difficulty_menu_second_screen[];
extern u8 difficulty_menu_third_screen[];
extern u8 difficulty_menu_fourth_screen[];
extern WordTable4 difficulty_menu_screen_table;

// On first use register the four blocks `difficulty_menu_first_screen`, `difficulty_menu_second_screen`, `difficulty_menu_third_screen` and
// `difficulty_menu_fourth_screen` through `gui_screen_init` (with the callbacks `difficulty_menu_init`,
// `difficulty_menu_shutdown`, `difficulty_menu_update`), each guarded by its own flag, then return word
// index of the table `difficulty_menu_screen_table`.
s32 difficulty_menu_get_screen(s32 index) {
    WordTable4 copy;
    if (difficulty_menu_screen_first_initialized == 0) {
        gui_screen_init(difficulty_menu_first_screen, (void *)difficulty_menu_init, (void *)difficulty_menu_shutdown,
                      (void *)difficulty_menu_update, 0, 0);
        difficulty_menu_screen_first_initialized = 1;
    }
    if (difficulty_menu_screen_second_initialized == 0) {
        gui_screen_init(difficulty_menu_second_screen, (void *)difficulty_menu_init, (void *)difficulty_menu_shutdown,
                      (void *)difficulty_menu_update, 0, 0);
        difficulty_menu_screen_second_initialized = 1;
    }
    if (difficulty_menu_screen_third_initialized == 0) {
        gui_screen_init(difficulty_menu_third_screen, (void *)difficulty_menu_init, (void *)difficulty_menu_shutdown,
                      (void *)difficulty_menu_update, 0, 0);
        difficulty_menu_screen_third_initialized = 1;
    }
    if (difficulty_menu_screen_fourth_initialized == 0) {
        gui_screen_init(difficulty_menu_fourth_screen, (void *)difficulty_menu_init, (void *)difficulty_menu_shutdown,
                      (void *)difficulty_menu_update, 0, 0);
        difficulty_menu_screen_fourth_initialized = 1;
    }
    copy = difficulty_menu_screen_table;
    return copy.f0[index];
}
