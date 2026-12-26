#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern char map_shared_screen_block[];
extern char map_shared_screen_enter_level[];
extern char map_shared_screen_exit_level[];
extern char map_shared_screen_update_level[];

s32 map_shared_screen_level_initialized = 0;

/* Initialize the referenced object once and return it. */
void *map_shared_screen_get_level(void) {
    if (map_shared_screen_level_initialized == 0) {
        gui_screen_init((s32 *)map_shared_screen_block, (s32)map_shared_screen_enter_level, (s32)map_shared_screen_exit_level, (s32)map_shared_screen_update_level, 0, 0);
        map_shared_screen_level_initialized = 1;
    }
    return map_shared_screen_block;
}
