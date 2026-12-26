#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_screen_init(s32 *p, s32 a, s32 b, s32 c, s32 d, s32 e);
extern void ui_players_screen_update(void);
extern u8 ui_players_screen_object[];
s32 ui_players_screen_ready = 0;
// Runs `gui_screen_init` once (guarded by `ui_players_screen_ready`) and returns the address of `ui_players_screen_object`.
void *ui_players_screen_get(void) {
    if (ui_players_screen_ready == 0) {
        gui_screen_init((s32 *)ui_players_screen_object, 0, 0, (s32)ui_players_screen_update, 0, 0);
        ui_players_screen_ready = 1;
    }
    return ui_players_screen_object;
}
