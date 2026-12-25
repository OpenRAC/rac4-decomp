/* cflags: -O2 -G8 */
#include "common.h"
#include "names/level_00.h"

typedef struct {
    u8 pad[0x10];
    s32 f10;
    s32 f14;
} Unk76EA40;

extern s32 D_00172798[];
extern Unk76EA40 *mp_session;
void func_L00_0076F280(void *);

/* Turns the join reply code in the network state into an error message code: codes 2, 4, 5, 6
   and 7 record the message and run the leave routine. Returns 0 for those and for code 3, and 1
   otherwise. */
s32 func_L00_0076EA40(void *session) {
    Unk76EA40 *menu = mp_session;
    s32 reply_code = D_00172798[0];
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
                menu->f10 = message_code;
                if (menu->f14 == 0) {
                    menu->f14 = message_code;
                }
            } while (0);
        } while (0);
    } while (0);
    func_L00_0076F280(session);
    ok = 0;
    goto done;
other:
    if (reply_code == 3) ok = 0;
done:
    return ok;
}
