#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void libc_strcpy(void *, void *);
extern void mp_clan_challenge_show_notices(void);
extern s32 **mp_session;
extern s8 mp_clan_challenge_notice_text[];
s32 mp_clan_challenge_game = 0;
s32 mp_clan_challenge_target = 0;
u8 mp_clan_challenge_reply_text_notice_pending = 0;

static inline u8 sel_valid(void) {
    s32 sel = mp_clan_challenge_target;
    if (sel == -1) {
        return 0;
    }
    return mp_clan_challenge_game != -1;
}

/* Handles a text reply from the challenged player: clears our pending challenge and keeps the
   reply text for display. */
s32 mp_clan_challenge_on_reply_text(s32 event, s32 *message) {
    s32 result = 2;
    s32 one = 1;
    s32 none;
    s32 *p;

    if (event == one) {
        mp_clan_challenge_show_notices();
    } else {
        p = *(s32 **)((u8 *)mp_session + 0x3C);
        none = -1;
        if (*p != none && sel_valid() && message[2] == mp_clan_challenge_target) {
            mp_clan_challenge_game = none;
            mp_clan_challenge_target = none;
            mp_clan_challenge_reply_text_notice_pending = one;
            libc_strcpy(mp_clan_challenge_notice_text, (u8 *)message + 0x1B);
            result = 0;
        }
    }
    return result;
}
