#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 func_L00_005C9F50(s32);
extern void mp_clan_challenge_show_notices(void);
s32 mp_clan_challenge_game = 0x73; /* retail .sdata value */
s32 mp_clan_challenge_target = -1;
s8 mp_clan_challenge_decline_notice_pending = 0;
extern s8 mp_clan_challenge_notice_text[];

typedef struct {
    s8 pad[0x3C];
    s32 *clan;
} MpSessionData;
extern MpSessionData *mp_session;

static inline u8 sel_valid(void) {
    if (mp_clan_challenge_target == -1) {
        return 0;
    }
    return mp_clan_challenge_game != -1;
}

/* Handles the reply from the challenged player that clears our pending challenge and prints a
   notice with their name, probably a refusal. */
s32 mp_clan_challenge_on_decline(s32 event, s32 *message) {
    s32 result = 2;
    s32 one = 1;
    s32 *p;
    s32 none;

    if (event == one) {
        mp_clan_challenge_show_notices();
    } else {
        p = mp_session->clan;
        none = -1;
        if (*p != none && sel_valid() && message[2] == mp_clan_challenge_target) {
            mp_clan_challenge_game = none;
            mp_clan_challenge_target = none;
            mp_clan_challenge_decline_notice_pending = one;
            result = 0;
            libc_sprintf(mp_clan_challenge_notice_text, (s8 *)func_L00_005C9F50(0x33E8), (s8 *)message + 0x1B);
        }
    }
    return result;
}
