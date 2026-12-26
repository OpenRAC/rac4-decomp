#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 gui_screen_init(s32 *p, s32 a, s32 b, s32 c, s32 d, s32 e);
extern void title_second_pad_warning_close(void);
extern u8 pad_warning_screen_block[];
s32 pad_warning_screen_level_initialized = 0;
// Runs `gui_screen_init` once (guarded by `pad_warning_screen_level_initialized`) and returns the level table.
void *pad_warning_screen_get_level(void) {
    if (pad_warning_screen_level_initialized == 0) {
        gui_screen_init((s32 *)pad_warning_screen_block, 0, 0, (s32)title_second_pad_warning_close, 0, 0);
        pad_warning_screen_level_initialized = 1;
    }
    return pad_warning_screen_block;
}
