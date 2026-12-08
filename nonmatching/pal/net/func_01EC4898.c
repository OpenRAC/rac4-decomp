/* cflags: @ee32-040921 -O2 -G0 -fno-gcse */
/*
 * PAL near match. SIZE ours 328 / disc 340.
 *
 * Address hoisting, saved registers and the common exit differ from the PAL 0x40 frame. The active-timer path assumes an active peer.
 * The PAL timer at 01EAB2A0 uses its __pal spelling because the unqualified C owner maps elsewhere. Reconcile the shared session and peer views before landing.
 * 4/6 checked references match at their offsets. 2/2 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EC4898 nonmatching/pal/net/func_01EC4898.c --diff
 */
#include "common.h"

typedef struct {
    s32 kind;
    s32 target;
    s32 flags;
    u32 length;
    s32 count;
    u8 data[0x200];
} SessionBatch;

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    u8 pad10[0xC];
    void *f1C;
    u32 f20[2];
    u32 f28[2];
    u32 f30;
    u32 f34[2];
    s32 f3C;
    u32 f40;
    s32 f44;
    s32 f48;
    u8 pad4C[0x20];
    u8 f6C[0x18];
    SessionBatch batch;
} SessionPeer;

typedef struct {
    s32 f00;
    u32 f04;
    s32 state;
    u8 pad0C[0x10];
    u32 f1C;
    u8 pad20[0x18];
    const u8 *f38;
    u32 f3C;
    u8 pad40[0x2C];
    u8 f6C;
    u8 f6D;
    u8 pad6E[0xE];
    s32 f7C;
    u8 pad80[0xC];
    u32 f8C[2];
    SessionPeer *peers[2];
    SessionPeer *active;
    u8 padA0[0x20];
} Session;

extern s32 func_01EC5618(s32 peer, s32 kind, s32 target, u8 *data, s32 size, s32 flags);
extern s32 func_01EC7920(s32 peer, void *data, s32 size, s32 kind);

extern s32 func_01EC49F0(u8 *session);
extern s32 func_01EC4AB8(Session *session, SessionPeer *peer);
extern s32 func_01EA7538(void);
extern s32 func_01EC7140(SessionPeer *peer);
extern s32 func_01EC5888(s32 *session, u8 *peer);
extern void func_01EAB2A0__pal(void *timer, u32 *time);

/* Update each configured peer and check the active connection timer. */
s32 func_01EC4898(Session *session, s32 readEvents)
{
    s32 result;
    SessionPeer **slot;
    SessionPeer *peer;
    u32 i;

    if (session->state == 2) {
        result = func_01EC49F0((u8 *)session);
        if (result != 0 || session->state == 2)
            goto done;
    }
    i = 0;
    slot = session->peers;
    do {
        peer = *slot++;
        if (peer != NULL && peer->f04 != 0) {
            result = func_01EC4AB8(session, peer);
            if (result != 0)
                goto done;
        }
        ++i;
    } while (i < 2);
    func_01EA7538();
    i = 0;
    slot = session->peers;
    do {
        peer = *slot++;
        if (peer != NULL && peer->f04 != 0) {
            result = func_01EC7140(peer);
            if (result != 0)
                goto done;
            if (readEvents != 0) {
                result = func_01EC5888((s32 *)session, (u8 *)peer);
                if (result != 0)
                    goto done;
            }
        }
        ++i;
    } while (i < 2);
    result = 0;
    if (session->state == 8 && session->active->f30 != 0) {
        u32 elapsed = 0;
        func_01EAB2A0__pal(session->active->f28, &elapsed);
        if (elapsed >= 30001)
            result = 0xCB2E;
    }
done:
    return result;
}
