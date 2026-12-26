/* cflags: -O2 -G8 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad[0x10];
    s32 error_code;
    s32 first_error_code;
} Unk76EA40;

extern s32 mp_game_join_reply_code[];
extern Unk76EA40 *mp_session;
void mp_game_leave(void *);

/* Turns the join reply code in the network state into an error message code: codes 2, 4, 5, 6
   and 7 record the message and run the leave routine. Returns 0 for those and for code 3, and 1
   otherwise. */
s32 mp_game_check_join_reply(void *session) {
    Unk76EA40 *menu = mp_session;
    s32 reply_code = mp_game_join_reply_code[0];
    s32 ok = 1;
    s32 message_code;
    if (reply_code == 5) {
        message_code = 0x3B;
    } else if (reply_code == 2) {
        message_code = 0x3C;
    } else if (reply_code == 4) {
        message_code = 0x3D;
    } else if (reply_code == 6) {
        message_code = 0x3E;
    } else if (reply_code == 7) {
        message_code = 0x33;
    } else {
        goto other;
    }
    /* Weight the shared state accesses for EE-GCC (docs/agents/levers.md). */
    do {
        do {
            do {
                menu->error_code = message_code;
                if (menu->first_error_code == 0) {
                    menu->first_error_code = message_code;
                }
            } while (0);
        } while (0);
    } while (0);
    mp_game_leave(session);
    ok = 0;
    goto done;
other:
    if (reply_code == 3) ok = 0;
done:
    return ok;
}
