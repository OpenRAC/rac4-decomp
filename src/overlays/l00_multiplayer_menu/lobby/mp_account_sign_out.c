/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_session;
extern void mp_clan_challenge_state_reset(void);
extern s32 mp_account_logout_checked(s32);
extern s32 func_L00_0077C668(s32);

/* Reads two state words of a global object, queries it twice, and returns the first query result unless the second query fails. */
s32 mp_account_sign_out(void) {
    s32 *obj = (s32 *)mp_session;
    s32 f34 = obj[0x34 / 4];
    s32 ret = func_L00_0077C668(obj[0x68 / 4]);
    mp_clan_challenge_state_reset();
    if (mp_account_logout_checked(f34) == 0) {
        ret = 0;
    }
    return ret;
}
