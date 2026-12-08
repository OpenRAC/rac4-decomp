/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session_shutdown.h"

struct Type2;

typedef struct {
    u8 pad00[0x1C];
    struct Type2 *f1C;
    u8 pad20[0x4C];
    u8 f6C[0x18];
} SessionPeer;

typedef struct {
    u8 pad00[8];
    s32 state;
    u8 pad0C[0x88];
    SessionPeer *peers[2];
    SessionPeer *active;
} Session;

extern s32 func_01EC7920(s32 peer, void *data, s32 size, s32 kind);
extern s32 func_01EC5248(u32 index);
extern s32 func_01EA71C8(void *buffer, s32 *out);
extern s32 func_01EC72E0(u32 size);
extern s32 func_01EA6FD0(u8 *buffer, void *source, u32 size);
extern s32 func_01EC6F70(s32 peer, s32 buffer, s32 size, u32 timeout);
extern void func_01EA76E8(struct Type2 *peer);
extern s32 D_0016954C[];

/* Drain the active connection, notify it, then close both peer slots. */
void func_01EC4630(u32 index, s32 reason)
{
    u8 reasonByte;
    s32 pending;
    Session *session = (Session *)func_01EC5248(index);
    s32 state;
    SessionPeer *peer;
    SessionPeer **slot;
    u32 i;

    if (session == NULL)
        return;
    state = session->state;
    if (state == 1)
        return;
    peer = session->active;
    if (peer != NULL) {
        if (state == 8) {
            u8 *buffer = peer->f6C;
            pending = 0;
            func_01EA71C8(buffer, &pending);
            if (pending != 0) {
                func_01EC72E0(pending);
                if (func_01EA6FD0((u8 *)D_0016954C[0], buffer, pending) == 0) {
                    func_01EC6F70((s32)peer, D_0016954C[0], pending, 10000);
                    if (func_01EA71C8(buffer, &pending) == 0 && pending != 0) {
                        func_01EC72E0(pending);
                        if (func_01EA6FD0((u8 *)D_0016954C[0], buffer, pending) == 0)
                            func_01EC6F70((s32)peer, D_0016954C[0], pending, 10000);
                    }
                }
            }
        }
        reasonByte = reason;
        session->state = 9;
        func_01EC7920((s32)peer, &reasonByte, 1, 0x20);
    }
    session->state = 10;
    i = 0;
    slot = session->peers;
    do {
        peer = *slot++;
        if (peer != NULL)
            func_01EA76E8(peer->f1C);
        ++i;
    } while (i < 2);
    session->state = 1;
}
