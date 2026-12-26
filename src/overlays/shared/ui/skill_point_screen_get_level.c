#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void skill_point_menu_open(void);
extern void skill_point_menu_unload(void);
extern void skill_point_menu_update(void);

s32 skill_point_screen_first_initialized_l00 = 0;
s32 skill_point_screen_second_initialized_l00 = 0;
s32 skill_point_screen_third_initialized_l00 = 0;
s32 skill_point_screen_fourth_initialized_l00 = 0;
extern u8 skill_point_screen_first_view[];
extern u8 skill_point_screen_second_view[];
extern u8 skill_point_screen_third_view[];
extern u8 skill_point_screen_fourth_view[];
extern WordTable4 skill_point_screen_table_level;

// On first use register the four blocks `skill_point_screen_first_view`, `skill_point_screen_second_view`, `skill_point_screen_third_view` and
// `skill_point_screen_fourth_view` through `gui_screen_init` (with the callbacks `skill_point_menu_open`,
// `skill_point_menu_unload`, `skill_point_menu_update`), each guarded by its own flag, then return word
// index of the table `skill_point_screen_table_level`.
s32 skill_point_screen_get_level(s32 index) {
    WordTable4 copy;
    if (skill_point_screen_first_initialized_l00 == 0) {
        gui_screen_init(skill_point_screen_first_view, (void *)skill_point_menu_open, (void *)skill_point_menu_unload,
                      (void *)skill_point_menu_update, 0, 0);
        skill_point_screen_first_initialized_l00 = 1;
    }
    if (skill_point_screen_second_initialized_l00 == 0) {
        gui_screen_init(skill_point_screen_second_view, (void *)skill_point_menu_open, (void *)skill_point_menu_unload,
                      (void *)skill_point_menu_update, 0, 0);
        skill_point_screen_second_initialized_l00 = 1;
    }
    if (skill_point_screen_third_initialized_l00 == 0) {
        gui_screen_init(skill_point_screen_third_view, (void *)skill_point_menu_open, (void *)skill_point_menu_unload,
                      (void *)skill_point_menu_update, 0, 0);
        skill_point_screen_third_initialized_l00 = 1;
    }
    if (skill_point_screen_fourth_initialized_l00 == 0) {
        gui_screen_init(skill_point_screen_fourth_view, (void *)skill_point_menu_open, (void *)skill_point_menu_unload,
                      (void *)skill_point_menu_update, 0, 0);
        skill_point_screen_fourth_initialized_l00 = 1;
    }
    copy = skill_point_screen_table_level;
    return copy.f0[index];
}
