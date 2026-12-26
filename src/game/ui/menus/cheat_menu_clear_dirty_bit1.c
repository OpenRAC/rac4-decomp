#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct CheatMenu {
    s32 f0;
    s32 f4;
    s32 dirty_flags;
    char pad[0x198];
} CheatMenu;

extern CheatMenu cheat_menu_screens[];
extern s32 gui_context_current(void);

/* Clears dirty bit 1 (unused part) of the current player's cheat menu. */
void cheat_menu_clear_dirty_bit1(void) {
    CheatMenu *e = &cheat_menu_screens[gui_context_current()];
    e->dirty_flags = e->dirty_flags & ~1;
}
