#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern char map_shared_screen[];
extern char map_shared_screen_enter[];
extern char map_marks_clear[];
extern char map_marks_update[];

s32 map_shared_screen_initialized = 0;

/* Initialize the referenced object once and return it. */
void *map_shared_screen_get(void) {
    if (map_shared_screen_initialized == 0) {
        gui_screen_init((s32 *)map_shared_screen, (s32)map_shared_screen_enter, (s32)map_marks_clear, (s32)map_marks_update, 0, 0);
        map_shared_screen_initialized = 1;
    }
    return map_shared_screen;
}
