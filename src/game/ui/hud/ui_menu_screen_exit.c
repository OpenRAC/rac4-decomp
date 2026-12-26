#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    void (*exit)(s32);
    s32 f8;
    s32 fC;
} MenuScreenHandlers;

extern void ui_player_apply_pending_mode(s32);
extern s32 gui_context_current(void);
extern s32 D_0021EDCC, is_online_game, D_0021EDD8, D_2215A4;
extern MenuScreenHandlers ui_menu_page_handlers[];
extern s16 D_1F362C[];
extern u8 ui_menu_states_short[];

// Pop and run every pending callback of the `ui_menu_states_short` entry of the current slot, then call `ui_player_apply_pending_mode`.
void ui_menu_screen_exit(void) {
    s32 id = gui_context_current();
    u8 *entry = ui_menu_states_short + id * 0x3C;
    void (*fn)(s32);
    MenuScreenHandlers *e;
    D_1F362C[0] = 0;
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        D_0021EDCC = D_2215A4;
    }
    while (*(s32 *)(entry + 0xC) > 0) {
        *(s32 *)(entry + 0xC) -= 1;
        e = &ui_menu_page_handlers[*(s32 *)(entry + 0xC)];
        fn = e->exit;
        if (fn != 0) {
            fn(id);
        }
    }
    ui_player_apply_pending_mode(id);
}
