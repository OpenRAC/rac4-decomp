#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void skill_point_menu_open(void);
extern void skill_point_menu_unload(void);
extern void skill_point_menu_update(void);

s32 skill_point_menu_screen_initialized = 0;
s32 skill_point_menu_screen_second_initialized = 0;
s32 skill_point_menu_screen_third_initialized = 0;
s32 skill_point_menu_screen_fourth_initialized = 0;
extern u8 skill_point_menu_first_screen[];
extern u8 skill_point_menu_second_screen[];
extern u8 skill_point_menu_third_screen[];
extern u8 skill_point_menu_fourth_screen[];
extern WordTable4 skill_point_menu_screen_table;

// On first use register the four blocks `skill_point_menu_first_screen`, `skill_point_menu_second_screen`, `skill_point_menu_third_screen` and
// `skill_point_menu_fourth_screen` through `gui_screen_init` (with the callbacks `skill_point_menu_open`,
// `skill_point_menu_unload`, `skill_point_menu_update`), each guarded by its own flag, then return word
// index of the table `skill_point_menu_screen_table`.
s32 skill_point_menu_get_screen(s32 index) {
    WordTable4 copy;
    if (skill_point_menu_screen_initialized == 0) {
        gui_screen_init(skill_point_menu_first_screen, (void *)skill_point_menu_open, (void *)skill_point_menu_unload,
                      (void *)skill_point_menu_update, 0, 0);
        skill_point_menu_screen_initialized = 1;
    }
    if (skill_point_menu_screen_second_initialized == 0) {
        gui_screen_init(skill_point_menu_second_screen, (void *)skill_point_menu_open, (void *)skill_point_menu_unload,
                      (void *)skill_point_menu_update, 0, 0);
        skill_point_menu_screen_second_initialized = 1;
    }
    if (skill_point_menu_screen_third_initialized == 0) {
        gui_screen_init(skill_point_menu_third_screen, (void *)skill_point_menu_open, (void *)skill_point_menu_unload,
                      (void *)skill_point_menu_update, 0, 0);
        skill_point_menu_screen_third_initialized = 1;
    }
    if (skill_point_menu_screen_fourth_initialized == 0) {
        gui_screen_init(skill_point_menu_fourth_screen, (void *)skill_point_menu_open, (void *)skill_point_menu_unload,
                      (void *)skill_point_menu_update, 0, 0);
        skill_point_menu_screen_fourth_initialized = 1;
    }
    copy = skill_point_menu_screen_table;
    return copy.f0[index];
}
