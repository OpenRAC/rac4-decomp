#include "common.h"
#include "names/game.h"

extern void ui_overlays_forget(s32 a, s32 b);
extern void team_upgrade_release_ui(void);
extern s32 gui_context_current(void);

/* Releases the slot 0x17 overlay and clears overlay bit 0x100 of the current player. */
void team_upgrade_screen_close(void) {
    team_upgrade_release_ui();
    ui_overlays_forget(gui_context_current(), 0x100);
}
