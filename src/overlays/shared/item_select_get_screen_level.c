#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void item_select_open(void);
extern void item_select_unload(void);
extern void item_select_update(void);

s32 item_select_screen_first_initialized_l00 = 0;
s32 item_select_screen_second_initialized_l00 = 0;
s32 item_select_screen_third_initialized_l00 = 0;
s32 item_select_screen_fourth_initialized_l00 = 0;
extern u8 item_select_screen_first_view[];
extern u8 item_select_screen_second_view[];
extern u8 item_select_screen_third_view[];
extern u8 item_select_screen_fourth_view[];
extern WordTable4 item_select_screen_table_level;

// On first use register the four blocks `item_select_screen_first_view`, `item_select_screen_second_view`, `item_select_screen_third_view` and
// `item_select_screen_fourth_view` through `gui_screen_init` (with the callbacks `item_select_open`,
// `item_select_unload`, `item_select_update`), each guarded by its own flag, then return word
// index of the table `item_select_screen_table_level`.
s32 item_select_get_screen_level(s32 index) {
    WordTable4 copy;
    if (item_select_screen_first_initialized_l00 == 0) {
        gui_screen_init(item_select_screen_first_view, (void *)item_select_open, (void *)item_select_unload,
                      (void *)item_select_update, 0, 0);
        item_select_screen_first_initialized_l00 = 1;
    }
    if (item_select_screen_second_initialized_l00 == 0) {
        gui_screen_init(item_select_screen_second_view, (void *)item_select_open, (void *)item_select_unload,
                      (void *)item_select_update, 0, 0);
        item_select_screen_second_initialized_l00 = 1;
    }
    if (item_select_screen_third_initialized_l00 == 0) {
        gui_screen_init(item_select_screen_third_view, (void *)item_select_open, (void *)item_select_unload,
                      (void *)item_select_update, 0, 0);
        item_select_screen_third_initialized_l00 = 1;
    }
    if (item_select_screen_fourth_initialized_l00 == 0) {
        gui_screen_init(item_select_screen_fourth_view, (void *)item_select_open, (void *)item_select_unload,
                      (void *)item_select_update, 0, 0);
        item_select_screen_fourth_initialized_l00 = 1;
    }
    copy = item_select_screen_table_level;
    return copy.f0[index];
}
