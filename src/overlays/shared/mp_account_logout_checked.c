#include "common.h"
#include "names/levels.h"

s32 mp_account_logout();

/* Calls `mp_account_logout` with a zero second argument and returns its result. */
s32 mp_account_logout_checked(s32 screen) {
    return mp_account_logout(screen, 0);
}
