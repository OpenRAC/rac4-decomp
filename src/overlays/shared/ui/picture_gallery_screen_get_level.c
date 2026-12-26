#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void picture_gallery_menu_init(void);
extern void picture_gallery_menu_shutdown(void);
extern void picture_gallery_menu_update(void);

s32 picture_gallery_screen_first_initialized_l00 = 0;
s32 picture_gallery_screen_second_initialized_l00 = 0;
s32 picture_gallery_screen_third_initialized_l00 = 0;
s32 picture_gallery_screen_fourth_initialized_l00 = 0;
extern u8 picture_gallery_screen_first_view[];
extern u8 picture_gallery_screen_second_view[];
extern u8 picture_gallery_screen_third_view[];
extern u8 picture_gallery_screen_fourth_view[];
extern WordTable4 picture_gallery_screen_table_level;

// On first use register the four blocks `picture_gallery_screen_first_view`, `picture_gallery_screen_second_view`, `picture_gallery_screen_third_view` and
// `picture_gallery_screen_fourth_view` through `gui_screen_init` (with the callbacks `picture_gallery_menu_init`,
// `picture_gallery_menu_shutdown`, `picture_gallery_menu_update`), each guarded by its own flag, then return word
// index of the table `picture_gallery_screen_table_level`.
s32 picture_gallery_screen_get_level(s32 index) {
    WordTable4 copy;
    if (picture_gallery_screen_first_initialized_l00 == 0) {
        gui_screen_init(picture_gallery_screen_first_view, (void *)picture_gallery_menu_init, (void *)picture_gallery_menu_shutdown,
                      (void *)picture_gallery_menu_update, 0, 0);
        picture_gallery_screen_first_initialized_l00 = 1;
    }
    if (picture_gallery_screen_second_initialized_l00 == 0) {
        gui_screen_init(picture_gallery_screen_second_view, (void *)picture_gallery_menu_init, (void *)picture_gallery_menu_shutdown,
                      (void *)picture_gallery_menu_update, 0, 0);
        picture_gallery_screen_second_initialized_l00 = 1;
    }
    if (picture_gallery_screen_third_initialized_l00 == 0) {
        gui_screen_init(picture_gallery_screen_third_view, (void *)picture_gallery_menu_init, (void *)picture_gallery_menu_shutdown,
                      (void *)picture_gallery_menu_update, 0, 0);
        picture_gallery_screen_third_initialized_l00 = 1;
    }
    if (picture_gallery_screen_fourth_initialized_l00 == 0) {
        gui_screen_init(picture_gallery_screen_fourth_view, (void *)picture_gallery_menu_init, (void *)picture_gallery_menu_shutdown,
                      (void *)picture_gallery_menu_update, 0, 0);
        picture_gallery_screen_fourth_initialized_l00 = 1;
    }
    copy = picture_gallery_screen_table_level;
    return copy.f0[index];
}
