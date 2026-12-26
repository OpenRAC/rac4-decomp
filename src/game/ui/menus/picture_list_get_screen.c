#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void picture_list_init(void);
extern void picture_list_shutdown(void);
extern void picture_list_update(void);

s32 picture_list_screen_first_initialized = 0;
s32 picture_list_screen_second_initialized = 0;
s32 picture_list_screen_third_initialized = 0;
s32 picture_list_screen_fourth_initialized = 0;
extern u8 picture_list_first_screen[];
extern u8 picture_list_second_screen[];
extern u8 picture_list_third_screen[];
extern u8 picture_list_fourth_screen[];
extern WordTable4 picture_list_screen_table;

// On first use register the four blocks `picture_list_first_screen`, `picture_list_second_screen`, `picture_list_third_screen` and
// `picture_list_fourth_screen` through `gui_screen_init` (with the callbacks `picture_list_init`,
// `picture_list_shutdown`, `picture_list_update`), each guarded by its own flag, then return word
// index of the table `picture_list_screen_table`.
s32 picture_list_get_screen(s32 index) {
    WordTable4 copy;
    if (picture_list_screen_first_initialized == 0) {
        gui_screen_init(picture_list_first_screen, (void *)picture_list_init, (void *)picture_list_shutdown,
                      (void *)picture_list_update, 0, 0);
        picture_list_screen_first_initialized = 1;
    }
    if (picture_list_screen_second_initialized == 0) {
        gui_screen_init(picture_list_second_screen, (void *)picture_list_init, (void *)picture_list_shutdown,
                      (void *)picture_list_update, 0, 0);
        picture_list_screen_second_initialized = 1;
    }
    if (picture_list_screen_third_initialized == 0) {
        gui_screen_init(picture_list_third_screen, (void *)picture_list_init, (void *)picture_list_shutdown,
                      (void *)picture_list_update, 0, 0);
        picture_list_screen_third_initialized = 1;
    }
    if (picture_list_screen_fourth_initialized == 0) {
        gui_screen_init(picture_list_fourth_screen, (void *)picture_list_init, (void *)picture_list_shutdown,
                      (void *)picture_list_update, 0, 0);
        picture_list_screen_fourth_initialized = 1;
    }
    copy = picture_list_screen_table;
    return copy.f0[index];
}
