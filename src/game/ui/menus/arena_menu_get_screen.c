#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void arena_menu_enter(void);
extern void arena_menu_leave(void);
extern void arena_menu_update(void);

s32 arena_menu_first_screen_initialized = 0;
s32 arena_menu_second_screen_initialized = 0;
s32 arena_menu_third_screen_initialized = 0;
s32 arena_menu_fourth_screen_initialized = 0;
extern u8 arena_menu_first_screen[];
extern u8 arena_menu_second_screen[];
extern u8 arena_menu_third_screen[];
extern u8 arena_menu_fourth_screen[];
extern WordTable4 arena_menu_screens;

// On first use register the four blocks `arena_menu_first_screen`, `arena_menu_second_screen`, `arena_menu_third_screen` and
// `arena_menu_fourth_screen` through `gui_screen_init` (with the callbacks `arena_menu_enter`,
// `arena_menu_leave`, `arena_menu_update`), each guarded by its own flag, then return word
// index of the table `arena_menu_screens`.
s32 arena_menu_get_screen(s32 index) {
    WordTable4 copy;
    if (arena_menu_first_screen_initialized == 0) {
        gui_screen_init(arena_menu_first_screen, (void *)arena_menu_enter, (void *)arena_menu_leave,
                      (void *)arena_menu_update, 0, 0);
        arena_menu_first_screen_initialized = 1;
    }
    if (arena_menu_second_screen_initialized == 0) {
        gui_screen_init(arena_menu_second_screen, (void *)arena_menu_enter, (void *)arena_menu_leave,
                      (void *)arena_menu_update, 0, 0);
        arena_menu_second_screen_initialized = 1;
    }
    if (arena_menu_third_screen_initialized == 0) {
        gui_screen_init(arena_menu_third_screen, (void *)arena_menu_enter, (void *)arena_menu_leave,
                      (void *)arena_menu_update, 0, 0);
        arena_menu_third_screen_initialized = 1;
    }
    if (arena_menu_fourth_screen_initialized == 0) {
        gui_screen_init(arena_menu_fourth_screen, (void *)arena_menu_enter, (void *)arena_menu_leave,
                      (void *)arena_menu_update, 0, 0);
        arena_menu_fourth_screen_initialized = 1;
    }
    copy = arena_menu_screens;
    return copy.f0[index];
}
