#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void arena_menu_enter(void);
extern void arena_menu_leave(void);
extern void arena_menu_update(void);

s32 arena_menu_screen_first_initialized_l00 = 0;
s32 arena_menu_screen_second_initialized_l00 = 0;
s32 arena_menu_screen_third_initialized_l00 = 0;
s32 arena_menu_screen_fourth_initialized_l00 = 0;
extern u8 arena_menu_screen_first_view[];
extern u8 arena_menu_screen_second_view[];
extern u8 arena_menu_screen_third_view[];
extern u8 arena_menu_screen_fourth_view[];
extern WordTable4 arena_menu_screen_table_level;

// On first use register the four blocks `arena_menu_screen_first_view`, `arena_menu_screen_second_view`, `arena_menu_screen_third_view` and
// `arena_menu_screen_fourth_view` through `gui_screen_init` (with the callbacks `arena_menu_enter`,
// `arena_menu_leave`, `arena_menu_update`), each guarded by its own flag, then return word
// index of the table `arena_menu_screen_table_level`.
s32 arena_menu_screen_get_level(s32 index) {
    WordTable4 copy;
    if (arena_menu_screen_first_initialized_l00 == 0) {
        gui_screen_init(arena_menu_screen_first_view, (void *)arena_menu_enter, (void *)arena_menu_leave,
                      (void *)arena_menu_update, 0, 0);
        arena_menu_screen_first_initialized_l00 = 1;
    }
    if (arena_menu_screen_second_initialized_l00 == 0) {
        gui_screen_init(arena_menu_screen_second_view, (void *)arena_menu_enter, (void *)arena_menu_leave,
                      (void *)arena_menu_update, 0, 0);
        arena_menu_screen_second_initialized_l00 = 1;
    }
    if (arena_menu_screen_third_initialized_l00 == 0) {
        gui_screen_init(arena_menu_screen_third_view, (void *)arena_menu_enter, (void *)arena_menu_leave,
                      (void *)arena_menu_update, 0, 0);
        arena_menu_screen_third_initialized_l00 = 1;
    }
    if (arena_menu_screen_fourth_initialized_l00 == 0) {
        gui_screen_init(arena_menu_screen_fourth_view, (void *)arena_menu_enter, (void *)arena_menu_leave,
                      (void *)arena_menu_update, 0, 0);
        arena_menu_screen_fourth_initialized_l00 = 1;
    }
    copy = arena_menu_screen_table_level;
    return copy.f0[index];
}
