#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void save_select_create_slot_panels(void);
extern void save_select_shutdown(void);
extern void save_dialog_update(void);

s32 save_dialog_first_screen_initialized = 0;
s32 save_dialog_second_screen_initialized = 0;
s32 save_dialog_third_screen_initialized = 0;
s32 save_dialog_fourth_screen_initialized = 0;
extern u8 save_dialog_first_screen[];
extern u8 save_dialog_second_screen[];
extern u8 save_dialog_third_screen[];
extern u8 save_dialog_fourth_screen[];
extern WordTable4 save_dialog_screens;

// On first use register the four blocks `save_dialog_first_screen`, `save_dialog_second_screen`, `save_dialog_third_screen` and
// `save_dialog_fourth_screen` through `gui_screen_init` (with the callbacks `save_select_create_slot_panels`,
// `save_select_shutdown`, `save_dialog_update`), each guarded by its own flag, then return word
// index of the table `save_dialog_screens`.
s32 save_dialog_get_screen(s32 index) {
    WordTable4 copy;
    if (save_dialog_first_screen_initialized == 0) {
        gui_screen_init(save_dialog_first_screen, (void *)save_select_create_slot_panels, (void *)save_select_shutdown,
                      (void *)save_dialog_update, 0, 0);
        save_dialog_first_screen_initialized = 1;
    }
    if (save_dialog_second_screen_initialized == 0) {
        gui_screen_init(save_dialog_second_screen, (void *)save_select_create_slot_panels, (void *)save_select_shutdown,
                      (void *)save_dialog_update, 0, 0);
        save_dialog_second_screen_initialized = 1;
    }
    if (save_dialog_third_screen_initialized == 0) {
        gui_screen_init(save_dialog_third_screen, (void *)save_select_create_slot_panels, (void *)save_select_shutdown,
                      (void *)save_dialog_update, 0, 0);
        save_dialog_third_screen_initialized = 1;
    }
    if (save_dialog_fourth_screen_initialized == 0) {
        gui_screen_init(save_dialog_fourth_screen, (void *)save_select_create_slot_panels, (void *)save_select_shutdown,
                      (void *)save_dialog_update, 0, 0);
        save_dialog_fourth_screen_initialized = 1;
    }
    copy = save_dialog_screens;
    return copy.f0[index];
}
