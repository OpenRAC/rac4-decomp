#include "common.h"
#include "names/core.h"
#include "names/level_00.h"

extern void libc_strcpy(void *, void *);
extern void func_L00_0070AED0(void);
extern s32 **mp_session;
extern s8 D_003F3E78[];
s32 mp_clan_challenge_game = 0;
s32 mp_clan_challenge_target = 0;
u8 D_00220A5F = 0;

static inline u8 sel_valid(void) {
    s32 sel = mp_clan_challenge_target;
    if (sel == -1) {
        return 0;
    }
    return mp_clan_challenge_game != -1;
}

/* Handles a text reply from the challenged player: clears our pending challenge and keeps the
   reply text for display. */
s32 func_L00_0070AD48(s32 event, s32 *message) {
    s32 result = 2;
    s32 one = 1;
    s32 none;
    s32 *p;

    if (event == one) {
        func_L00_0070AED0();
    } else {
        p = *(s32 **)((u8 *)mp_session + 0x3C);
        none = -1;
        if (*p != none && sel_valid() && message[2] == mp_clan_challenge_target) {
            mp_clan_challenge_game = none;
            mp_clan_challenge_target = none;
            D_00220A5F = one;
            libc_strcpy(D_003F3E78, (u8 *)message + 0x1B);
            result = 0;
        }
    }
    return result;
}
