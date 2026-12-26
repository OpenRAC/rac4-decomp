#include "common.h"
#include "names/levels.h"

// True when +0x298 is clear or `mp_lobby_menu_count_teams` reports at least 2.

typedef struct LobbyScreen {
    char _p0[0x298];
    u8 f298;
} LobbyScreen;

extern s32 mp_lobby_menu_count_teams(LobbyScreen *arg0);

/* Returns 1 when the flag at +0x298 is clear or `mp_lobby_menu_count_teams` reports at least 2. */
s32 mp_lobby_menu_can_start(LobbyScreen *page) {
    s32 can_start = 0;

    if (page->f298 == 0 || mp_lobby_menu_count_teams(page) >= 2) {
        can_start = 1;
    }
    return can_start;
}
