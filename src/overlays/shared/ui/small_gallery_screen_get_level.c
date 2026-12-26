#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void small_gallery_menu_init(void);
extern void small_gallery_menu_shutdown(void);
extern void small_gallery_menu_update(void);

s32 small_gallery_screen_first_initialized_l00 = 0;
s32 small_gallery_screen_second_initialized_l00 = 0;
s32 small_gallery_screen_third_initialized_l00 = 0;
s32 small_gallery_screen_fourth_initialized_l00 = 0;
extern u8 small_gallery_screen_first_view[];
extern u8 small_gallery_screen_second_view[];
extern u8 small_gallery_screen_third_view[];
extern u8 small_gallery_screen_fourth_view[];
extern WordTable4 small_gallery_screen_table_level;

// On first use register the four blocks `small_gallery_screen_first_view`, `small_gallery_screen_second_view`, `small_gallery_screen_third_view` and
// `small_gallery_screen_fourth_view` through `gui_screen_init` (with the callbacks `small_gallery_menu_init`,
// `small_gallery_menu_shutdown`, `small_gallery_menu_update`), each guarded by its own flag, then return word
// index of the table `small_gallery_screen_table_level`.
s32 small_gallery_screen_get_level(s32 index) {
    WordTable4 copy;
    if (small_gallery_screen_first_initialized_l00 == 0) {
        gui_screen_init(small_gallery_screen_first_view, (void *)small_gallery_menu_init, (void *)small_gallery_menu_shutdown,
                      (void *)small_gallery_menu_update, 0, 0);
        small_gallery_screen_first_initialized_l00 = 1;
    }
    if (small_gallery_screen_second_initialized_l00 == 0) {
        gui_screen_init(small_gallery_screen_second_view, (void *)small_gallery_menu_init, (void *)small_gallery_menu_shutdown,
                      (void *)small_gallery_menu_update, 0, 0);
        small_gallery_screen_second_initialized_l00 = 1;
    }
    if (small_gallery_screen_third_initialized_l00 == 0) {
        gui_screen_init(small_gallery_screen_third_view, (void *)small_gallery_menu_init, (void *)small_gallery_menu_shutdown,
                      (void *)small_gallery_menu_update, 0, 0);
        small_gallery_screen_third_initialized_l00 = 1;
    }
    if (small_gallery_screen_fourth_initialized_l00 == 0) {
        gui_screen_init(small_gallery_screen_fourth_view, (void *)small_gallery_menu_init, (void *)small_gallery_menu_shutdown,
                      (void *)small_gallery_menu_update, 0, 0);
        small_gallery_screen_fourth_initialized_l00 = 1;
    }
    copy = small_gallery_screen_table_level;
    return copy.f0[index];
}
