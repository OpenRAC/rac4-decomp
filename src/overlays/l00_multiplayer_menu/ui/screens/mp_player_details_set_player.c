#include "common.h"
#include "names/levels.h"

// Store account_id at +0x260 and arg2 at +0x26C, clear +0x264 and set +0x26E.

typedef struct PlayerDetailsScreen {
    char _p0[0x260];
    s32 account_id;
    s32 presence;
    char _p268[0x26C - 0x268];
    u8 f26C;
    char _p26D[0x26E - 0x26D];
    u8 request_account;
} PlayerDetailsScreen;

void mp_player_details_set_player(PlayerDetailsScreen *screen, s32 account_id, u8 arg2) {
    screen->f26C = arg2;
    screen->request_account = 1;
    screen->account_id = account_id;
    screen->presence = 0;
}
