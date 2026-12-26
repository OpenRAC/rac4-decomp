#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void save_select_create_slot_panels(void);
extern void save_select_shutdown(void);
extern void save_dialog_update(void);

s32 save_select_screen_first_initialized_l00 = 0;
s32 save_select_screen_second_initialized_l00 = 0;
s32 save_select_screen_third_initialized_l00 = 0;
s32 save_select_screen_fourth_initialized_l00 = 0;
extern u8 save_select_screen_first_view[];
extern u8 save_select_screen_second_view[];
extern u8 save_select_screen_third_view[];
extern u8 save_select_screen_fourth_view[];
extern WordTable4 save_select_screen_table_level;

// On first use register the four blocks `save_select_screen_first_view`, `save_select_screen_second_view`, `save_select_screen_third_view` and
// `save_select_screen_fourth_view` through `gui_screen_init` (with the callbacks `save_select_create_slot_panels`,
// `save_select_shutdown`, `save_dialog_update`), each guarded by its own flag, then return word
// index of the table `save_select_screen_table_level`.
s32 save_select_get_screen(s32 index) {
    WordTable4 copy;
    if (save_select_screen_first_initialized_l00 == 0) {
        gui_screen_init(save_select_screen_first_view, (void *)save_select_create_slot_panels, (void *)save_select_shutdown,
                      (void *)save_dialog_update, 0, 0);
        save_select_screen_first_initialized_l00 = 1;
    }
    if (save_select_screen_second_initialized_l00 == 0) {
        gui_screen_init(save_select_screen_second_view, (void *)save_select_create_slot_panels, (void *)save_select_shutdown,
                      (void *)save_dialog_update, 0, 0);
        save_select_screen_second_initialized_l00 = 1;
    }
    if (save_select_screen_third_initialized_l00 == 0) {
        gui_screen_init(save_select_screen_third_view, (void *)save_select_create_slot_panels, (void *)save_select_shutdown,
                      (void *)save_dialog_update, 0, 0);
        save_select_screen_third_initialized_l00 = 1;
    }
    if (save_select_screen_fourth_initialized_l00 == 0) {
        gui_screen_init(save_select_screen_fourth_view, (void *)save_select_create_slot_panels, (void *)save_select_shutdown,
                      (void *)save_dialog_update, 0, 0);
        save_select_screen_fourth_initialized_l00 = 1;
    }
    copy = save_select_screen_table_level;
    return copy.f0[index];
}
