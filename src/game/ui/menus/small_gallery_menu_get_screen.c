#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void small_gallery_menu_init(void);
extern void small_gallery_menu_shutdown(void);
extern void small_gallery_menu_update(void);

s32 small_gallery_menu_screen_first_initialized = 0;
s32 small_gallery_menu_screen_second_initialized = 0;
s32 small_gallery_menu_screen_third_initialized = 0;
s32 small_gallery_menu_screen_fourth_initialized = 0;
extern u8 small_gallery_menu_first_screen[];
extern u8 small_gallery_menu_second_screen[];
extern u8 small_gallery_menu_third_screen[];
extern u8 small_gallery_menu_fourth_screen[];
extern WordTable4 small_gallery_menu_screen_table;

// On first use register the four blocks `small_gallery_menu_first_screen`, `small_gallery_menu_second_screen`, `small_gallery_menu_third_screen` and
// `small_gallery_menu_fourth_screen` through `gui_screen_init` (with the callbacks `small_gallery_menu_init`,
// `small_gallery_menu_shutdown`, `small_gallery_menu_update`), each guarded by its own flag, then return word
// index of the table `small_gallery_menu_screen_table`.
s32 small_gallery_menu_get_screen(s32 index) {
    WordTable4 copy;
    if (small_gallery_menu_screen_first_initialized == 0) {
        gui_screen_init(small_gallery_menu_first_screen, (void *)small_gallery_menu_init, (void *)small_gallery_menu_shutdown,
                      (void *)small_gallery_menu_update, 0, 0);
        small_gallery_menu_screen_first_initialized = 1;
    }
    if (small_gallery_menu_screen_second_initialized == 0) {
        gui_screen_init(small_gallery_menu_second_screen, (void *)small_gallery_menu_init, (void *)small_gallery_menu_shutdown,
                      (void *)small_gallery_menu_update, 0, 0);
        small_gallery_menu_screen_second_initialized = 1;
    }
    if (small_gallery_menu_screen_third_initialized == 0) {
        gui_screen_init(small_gallery_menu_third_screen, (void *)small_gallery_menu_init, (void *)small_gallery_menu_shutdown,
                      (void *)small_gallery_menu_update, 0, 0);
        small_gallery_menu_screen_third_initialized = 1;
    }
    if (small_gallery_menu_screen_fourth_initialized == 0) {
        gui_screen_init(small_gallery_menu_fourth_screen, (void *)small_gallery_menu_init, (void *)small_gallery_menu_shutdown,
                      (void *)small_gallery_menu_update, 0, 0);
        small_gallery_menu_screen_fourth_initialized = 1;
    }
    copy = small_gallery_menu_screen_table;
    return copy.f0[index];
}
