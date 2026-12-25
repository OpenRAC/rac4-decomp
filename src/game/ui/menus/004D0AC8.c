#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Entry1A4 {
    s32 f0;
    s32 f4;
    s32 f8;
    char pad[0x198];
} Entry1A4;

extern Entry1A4 cheat_menu_screens[];
extern s32 gui_context_current(void);

/* Clears dirty bit 1 (unused part) of the current player's cheat menu. */
void func_004D0AC8(void) {
    Entry1A4 *e = &cheat_menu_screens[gui_context_current()];
    e->f8 = e->f8 & ~1;
}
