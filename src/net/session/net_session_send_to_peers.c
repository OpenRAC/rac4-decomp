/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; } Item_14;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; u8 pad14[0x50 - 0x14]; } Item_50;
typedef struct { s32 f0; u8 pad4[0x184 - 4]; Item_50 *f184; u8 pad188[0x194 - 0x188]; s32 *f194; u8 pad198[0x19C - 0x198]; u16 f19C; } Ctx_19C;
extern s32 func_01EBE908(s32, s32 *, u32, s32, s32);
/* Sends the spans to the count peers listed in peers, or to every connected peer (states 3 and 4)
   when peers is null. Returns 0xD2F3 when there is nobody to send to. */
s32 net_session_send_to_peers(Ctx_19C *session, Item_14 **peers, u32 count, u16 send_flags, s32 spans) {
    Item_50 *peer;
    u32 i;
    s32 result;
    if (peers != NULL) {
        for (i = 0; i < count; i++) {
            Item_14 *target = peers[i];
            if (target->f4 != 0 && target->fC != 0) {
                session->f194[i] = target->f4;
            } else if (peers[i]->f8 != 0 && peers[i]->f10 != 0) {
                session->f194[i] = peers[i]->f8;
            } else {
                session->f194[i] = 0;
            }
        }
    } else {
        count = 0;
        peer = session->f184;
        for (i = 0; i < session->f19C; i++) {
            if ((u32)(peer->f0 - 3) < 2U) {
                if (peer->f4 != 0 && peer->fC != 0) {
                    session->f194[count++] = peer->f4;
                } else if (peer->f8 != 0 && peer->f10 != 0) {
                    session->f194[count++] = peer->f8;
                }
            }
            peer++;
        }
    }
    if (count != 0) {
        result = func_01EBE908(session->f0, session->f194, count, send_flags, spans);
    } else {
        result = 0xD2F3;
    }
    return result;
}
