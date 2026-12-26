#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void timer_tick(s32 arg0);
extern void asset_load_poll(void);
extern s32 ui_players_screen_timers[];
extern s32 D_00221534;

// Calls `timer_tick` on each 0x54-byte entry of the 0x150-byte table at `ui_players_screen_timers`, bumps a counter, then calls `asset_load_poll`.
void ui_players_screen_update(void) {
    u8 *p = (u8 *)ui_players_screen_timers;
    u8 *end = (u8 *)ui_players_screen_timers + 0x150;

    do {
        timer_tick((s32)p);
        p += 0x54;
    } while ((s32)p < (s32)end);
    D_00221534 = D_00221534 + 1;
    asset_load_poll();
}
