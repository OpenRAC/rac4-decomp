#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_007690F8(s32);
extern u8 *mp_session;

/* Sends a request on the clan object, probably withdrawing an invitation (the id argument is not
   used), and flags the sent list for refresh. Returns 1. */
s32 mp_clan_invite_screen_cancel_invite(u8 *screen, s32 player_id) {
    func_007690F8(*(s32 *)(mp_session + 0x3C));
    screen[0x260] = 1;
    return 1;
}
