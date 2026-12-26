#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void help_log_open(void);
extern void help_log_unload(void);
extern void help_log_update(void);

s32 help_log_screen_first_initialized_l00 = 0;
s32 help_log_screen_second_initialized_l00 = 0;
s32 help_log_screen_third_initialized_l00 = 0;
s32 help_log_screen_fourth_initialized_l00 = 0;
extern u8 help_log_screen_first_view[];
extern u8 help_log_screen_second_view[];
extern u8 help_log_screen_third_view[];
extern u8 help_log_screen_fourth_view[];
extern WordTable4 help_log_screen_table_level;

// On first use register the four blocks `help_log_screen_first_view`, `help_log_screen_second_view`, `help_log_screen_third_view` and
// `help_log_screen_fourth_view` through `gui_screen_init` (with the callbacks `help_log_open`,
// `help_log_unload`, `help_log_update`), each guarded by its own flag, then return word
// index of the table `help_log_screen_table_level`.
s32 help_log_screen_get_level(s32 index) {
    WordTable4 copy;
    if (help_log_screen_first_initialized_l00 == 0) {
        gui_screen_init(help_log_screen_first_view, (void *)help_log_open, (void *)help_log_unload,
                      (void *)help_log_update, 0, 0);
        help_log_screen_first_initialized_l00 = 1;
    }
    if (help_log_screen_second_initialized_l00 == 0) {
        gui_screen_init(help_log_screen_second_view, (void *)help_log_open, (void *)help_log_unload,
                      (void *)help_log_update, 0, 0);
        help_log_screen_second_initialized_l00 = 1;
    }
    if (help_log_screen_third_initialized_l00 == 0) {
        gui_screen_init(help_log_screen_third_view, (void *)help_log_open, (void *)help_log_unload,
                      (void *)help_log_update, 0, 0);
        help_log_screen_third_initialized_l00 = 1;
    }
    if (help_log_screen_fourth_initialized_l00 == 0) {
        gui_screen_init(help_log_screen_fourth_view, (void *)help_log_open, (void *)help_log_unload,
                      (void *)help_log_update, 0, 0);
        help_log_screen_fourth_initialized_l00 = 1;
    }
    copy = help_log_screen_table_level;
    return copy.f0[index];
}
