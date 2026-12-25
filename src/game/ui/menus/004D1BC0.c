#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Entry1A4 {
    s32 f0;
    s32 f4;
    s32 f8;
    char pad[0x150];
} Entry1A4;

extern Entry1A4 picture_list_screens[];
extern s32 gui_context_current(void);

/* Clears dirty bit 1 (unused part) of the current player's picture list screen. */
void func_004D1BC0(void) {
    Entry1A4 *e = &picture_list_screens[gui_context_current()];
    e->f8 = e->f8 & ~1;
}
