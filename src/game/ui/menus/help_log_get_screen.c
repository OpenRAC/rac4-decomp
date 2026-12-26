#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct __attribute__((packed)) {
    u32 f0[4];
} WordTable4;

extern void *gui_screen_init(void *, void *, void *, void *, void *, void *);
extern void help_log_open(void);
extern void help_log_unload(void);
extern void help_log_update(void);

s32 help_log_screen_first_initialized = 0;
s32 help_log_screen_second_initialized = 0;
s32 help_log_screen_third_initialized = 0;
s32 help_log_screen_fourth_initialized = 0;
extern u8 help_log_first_screen[];
extern u8 help_log_second_screen[];
extern u8 help_log_third_screen[];
extern u8 help_log_fourth_screen[];
extern WordTable4 help_log_screen_table;

// On first use register the four blocks `help_log_first_screen`, `help_log_second_screen`, `help_log_third_screen` and
// `help_log_fourth_screen` through `gui_screen_init` (with the callbacks `help_log_open`,
// `help_log_unload`, `help_log_update`), each guarded by its own flag, then return word
// index of the table `help_log_screen_table`.
s32 help_log_get_screen(s32 index) {
    WordTable4 copy;
    if (help_log_screen_first_initialized == 0) {
        gui_screen_init(help_log_first_screen, (void *)help_log_open, (void *)help_log_unload,
                      (void *)help_log_update, 0, 0);
        help_log_screen_first_initialized = 1;
    }
    if (help_log_screen_second_initialized == 0) {
        gui_screen_init(help_log_second_screen, (void *)help_log_open, (void *)help_log_unload,
                      (void *)help_log_update, 0, 0);
        help_log_screen_second_initialized = 1;
    }
    if (help_log_screen_third_initialized == 0) {
        gui_screen_init(help_log_third_screen, (void *)help_log_open, (void *)help_log_unload,
                      (void *)help_log_update, 0, 0);
        help_log_screen_third_initialized = 1;
    }
    if (help_log_screen_fourth_initialized == 0) {
        gui_screen_init(help_log_fourth_screen, (void *)help_log_open, (void *)help_log_unload,
                      (void *)help_log_update, 0, 0);
        help_log_screen_fourth_initialized = 1;
    }
    copy = help_log_screen_table;
    return copy.f0[index];
}
