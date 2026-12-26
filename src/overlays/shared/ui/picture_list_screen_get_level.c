#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void picture_list_init(void);
extern void picture_list_shutdown(void);
extern void picture_list_update(void);

s32 picture_list_screen_first_initialized_l00 = 0;
s32 picture_list_screen_second_initialized_l00 = 0;
s32 picture_list_screen_third_initialized_l00 = 0;
s32 picture_list_screen_fourth_initialized_l00 = 0;
extern u8 picture_list_screen_first_view[];
extern u8 picture_list_screen_second_view[];
extern u8 picture_list_screen_third_view[];
extern u8 picture_list_screen_fourth_view[];
extern WordTable4 picture_list_screen_table_level;

// On first use register the four blocks `picture_list_screen_first_view`, `picture_list_screen_second_view`, `picture_list_screen_third_view` and
// `picture_list_screen_fourth_view` through `gui_screen_init` (with the callbacks `picture_list_init`,
// `picture_list_shutdown`, `picture_list_update`), each guarded by its own flag, then return word
// index of the table `picture_list_screen_table_level`.
s32 picture_list_screen_get_level(s32 index) {
    WordTable4 copy;
    if (picture_list_screen_first_initialized_l00 == 0) {
        gui_screen_init(picture_list_screen_first_view, (void *)picture_list_init, (void *)picture_list_shutdown,
                      (void *)picture_list_update, 0, 0);
        picture_list_screen_first_initialized_l00 = 1;
    }
    if (picture_list_screen_second_initialized_l00 == 0) {
        gui_screen_init(picture_list_screen_second_view, (void *)picture_list_init, (void *)picture_list_shutdown,
                      (void *)picture_list_update, 0, 0);
        picture_list_screen_second_initialized_l00 = 1;
    }
    if (picture_list_screen_third_initialized_l00 == 0) {
        gui_screen_init(picture_list_screen_third_view, (void *)picture_list_init, (void *)picture_list_shutdown,
                      (void *)picture_list_update, 0, 0);
        picture_list_screen_third_initialized_l00 = 1;
    }
    if (picture_list_screen_fourth_initialized_l00 == 0) {
        gui_screen_init(picture_list_screen_fourth_view, (void *)picture_list_init, (void *)picture_list_shutdown,
                      (void *)picture_list_update, 0, 0);
        picture_list_screen_fourth_initialized_l00 = 1;
    }
    copy = picture_list_screen_table_level;
    return copy.f0[index];
}
