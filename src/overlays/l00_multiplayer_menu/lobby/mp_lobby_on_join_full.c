#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern void mp_lobby_host_time_stamp(void);
u8 mp_lobby_join_reply_pending = 0;
u8 mp_lobby_join_accepted = 0;
extern s32 mp_lobby_slots[];
extern u8 mp_lobby_status_text[];

/* When waiting for an answer and the sender leads the lobby, puts message 0x3632 with their name
   in the status text and clears the waiting flags. Returns 2. */
s32 mp_lobby_on_join_full(s32 event, u8 *message) {
    mp_lobby_host_time_stamp();
    if (event == 0) {
        if (mp_lobby_join_reply_pending != 0) {
            if (*(s32 *)(message + 8) == mp_lobby_slots[0]) {
                libc_sprintf(mp_lobby_status_text, text_get(0x3632), message + 0x1B);
                mp_lobby_join_accepted = 0;
                mp_lobby_join_reply_pending = 0;
            }
        }
    }
    return 2;
}
