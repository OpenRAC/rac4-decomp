#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 libc_sscanf(void *p, const char *fmt, ...);
extern s32 func_L00_005C9F50(s32);
extern void mp_clan_challenge_show_notices(void);
extern const char mp_clan_challenge_accept_scan_format[];
extern s8 mp_clan_challenge_notice_text[];

typedef struct {
    s8 f0[0x3C];
    s32 *f3C;
} MpSession;

extern MpSession *mp_session;
s32 mp_clan_challenge_game = 0x73;
s32 mp_clan_challenge_target = -1;
s32 D_00220A50 = 0;
s32 mp_clan_challenge_accepted_game_id = 0;
s32 mp_clan_challenge_accepted_world_id = 0;
s8 mp_clan_challenge_accept_notice_pending = 0;

static inline u8 sel_valid(void)
{
    if (mp_clan_challenge_target == -1) {
        return 0;
    }
    return mp_clan_challenge_game != -1;
}

/* Handles the reply accepting our clan challenge: reads three values from the message, clears
   the pending challenge and formats the notice. */
s32 mp_clan_challenge_on_accept(s32 event, s32 *message)
{
    s32 result = 2;
    s32 one = 1;
    s32 *p;
    s32 none;
    s32 f0;
    s32 f4;
    s32 f8;

    if (event == one) {
        mp_clan_challenge_show_notices();
    } else {
        p = mp_session->f3C;
        none = -1;
        if (*p != none && sel_valid() && message[2] == mp_clan_challenge_target) {
            if (libc_sscanf((u8 *)message + 0x1B, mp_clan_challenge_accept_scan_format, &f0, &f4, &f8) == 3) {
                mp_clan_challenge_target = none;
                mp_clan_challenge_game = none;
                D_00220A50 = f8;
                mp_clan_challenge_accepted_world_id = f0;
                mp_clan_challenge_accepted_game_id = f4;
                mp_clan_challenge_accept_notice_pending = one;
                result = 0;
                libc_sprintf(mp_clan_challenge_notice_text, (s8 *)func_L00_005C9F50(0x3449), (s8 *)message + 0x36);
            }
        }
    }
    return result;
}
