#include "pal/request_761c88.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 libc_sprintf(s8 *dst, s8 *format, ...);
extern const char *text_get(s32 id);
extern void mp_lobby_host_time_stamp_pal(void);

u8 mp_lobby_join_reply_pending = 0;
u8 mp_lobby_join_accepted = 0;
extern s32 mp_lobby_slots[];
extern s8 mp_lobby_status_text[];

/* When waiting for an answer and the sender leads the lobby, puts message 0x3632 with their name
   in the status text and clears the waiting flags. Returns 2. */
s32 mp_lobby_on_join_full(s32 status, PalRequest761C88 *request)
{
    mp_lobby_host_time_stamp_pal();
    if (status == 0 && mp_lobby_join_reply_pending != 0 && request->word_08 == mp_lobby_slots[0]) {
        libc_sprintf(mp_lobby_status_text, (s8 *)text_get(0x3632), request->text_1b);
        mp_lobby_join_accepted = 0;
        mp_lobby_join_reply_pending = 0;
    }
    return 2;
}
