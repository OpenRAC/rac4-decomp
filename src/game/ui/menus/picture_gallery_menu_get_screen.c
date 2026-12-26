#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void picture_gallery_menu_init(void);
extern void picture_gallery_menu_shutdown(void);
extern void picture_gallery_menu_update(void);

s32 picture_gallery_menu_screen_first_initialized = 0;
s32 picture_gallery_menu_screen_second_initialized = 0;
s32 picture_gallery_menu_screen_third_initialized = 0;
s32 picture_gallery_menu_screen_fourth_initialized = 0;
extern u8 picture_gallery_menu_first_screen[];
extern u8 picture_gallery_menu_second_screen[];
extern u8 picture_gallery_menu_third_screen[];
extern u8 picture_gallery_menu_fourth_screen[];
extern WordTable4 picture_gallery_menu_screen_table;

// On first use register the four blocks `picture_gallery_menu_first_screen`, `picture_gallery_menu_second_screen`, `picture_gallery_menu_third_screen` and
// `picture_gallery_menu_fourth_screen` through `gui_screen_init` (with the callbacks `picture_gallery_menu_init`,
// `picture_gallery_menu_shutdown`, `picture_gallery_menu_update`), each guarded by its own flag, then return word
// index of the table `picture_gallery_menu_screen_table`.
s32 picture_gallery_menu_get_screen(s32 index) {
    WordTable4 copy;
    if (picture_gallery_menu_screen_first_initialized == 0) {
        gui_screen_init(picture_gallery_menu_first_screen, (void *)picture_gallery_menu_init, (void *)picture_gallery_menu_shutdown,
                      (void *)picture_gallery_menu_update, 0, 0);
        picture_gallery_menu_screen_first_initialized = 1;
    }
    if (picture_gallery_menu_screen_second_initialized == 0) {
        gui_screen_init(picture_gallery_menu_second_screen, (void *)picture_gallery_menu_init, (void *)picture_gallery_menu_shutdown,
                      (void *)picture_gallery_menu_update, 0, 0);
        picture_gallery_menu_screen_second_initialized = 1;
    }
    if (picture_gallery_menu_screen_third_initialized == 0) {
        gui_screen_init(picture_gallery_menu_third_screen, (void *)picture_gallery_menu_init, (void *)picture_gallery_menu_shutdown,
                      (void *)picture_gallery_menu_update, 0, 0);
        picture_gallery_menu_screen_third_initialized = 1;
    }
    if (picture_gallery_menu_screen_fourth_initialized == 0) {
        gui_screen_init(picture_gallery_menu_fourth_screen, (void *)picture_gallery_menu_init, (void *)picture_gallery_menu_shutdown,
                      (void *)picture_gallery_menu_update, 0, 0);
        picture_gallery_menu_screen_fourth_initialized = 1;
    }
    copy = picture_gallery_menu_screen_table;
    return copy.f0[index];
}
