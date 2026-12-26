#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void difficulty_menu_init(void);
extern void difficulty_menu_shutdown(void);
extern void difficulty_menu_update(void);

s32 difficulty_menu_screen_first_initialized_l00 = 0;
s32 difficulty_menu_screen_second_initialized_l00 = 0;
s32 difficulty_menu_screen_third_initialized_l00 = 0;
s32 difficulty_menu_screen_fourth_initialized_l00 = 0;
extern u8 difficulty_menu_screen_first_view[];
extern u8 difficulty_menu_screen_second_view[];
extern u8 difficulty_menu_screen_third_view[];
extern u8 difficulty_menu_screen_fourth_view[];
extern WordTable4 difficulty_menu_screen_table_level;

// On first use register the four blocks `difficulty_menu_screen_first_view`, `difficulty_menu_screen_second_view`, `difficulty_menu_screen_third_view` and
// `difficulty_menu_screen_fourth_view` through `gui_screen_init` (with the callbacks `difficulty_menu_init`,
// `difficulty_menu_shutdown`, `difficulty_menu_update`), each guarded by its own flag, then return word
// index of the table `difficulty_menu_screen_table_level`.
s32 difficulty_menu_get_screen_level(s32 index) {
    WordTable4 copy;
    if (difficulty_menu_screen_first_initialized_l00 == 0) {
        gui_screen_init(difficulty_menu_screen_first_view, (void *)difficulty_menu_init, (void *)difficulty_menu_shutdown,
                      (void *)difficulty_menu_update, 0, 0);
        difficulty_menu_screen_first_initialized_l00 = 1;
    }
    if (difficulty_menu_screen_second_initialized_l00 == 0) {
        gui_screen_init(difficulty_menu_screen_second_view, (void *)difficulty_menu_init, (void *)difficulty_menu_shutdown,
                      (void *)difficulty_menu_update, 0, 0);
        difficulty_menu_screen_second_initialized_l00 = 1;
    }
    if (difficulty_menu_screen_third_initialized_l00 == 0) {
        gui_screen_init(difficulty_menu_screen_third_view, (void *)difficulty_menu_init, (void *)difficulty_menu_shutdown,
                      (void *)difficulty_menu_update, 0, 0);
        difficulty_menu_screen_third_initialized_l00 = 1;
    }
    if (difficulty_menu_screen_fourth_initialized_l00 == 0) {
        gui_screen_init(difficulty_menu_screen_fourth_view, (void *)difficulty_menu_init, (void *)difficulty_menu_shutdown,
                      (void *)difficulty_menu_update, 0, 0);
        difficulty_menu_screen_fourth_initialized_l00 = 1;
    }
    copy = difficulty_menu_screen_table_level;
    return copy.f0[index];
}
