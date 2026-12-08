/* cflags: @ee32-040921 -O2 -G0 */
/*
 * PAL near match. SIZE ours 636 / disc 652.
 *
 * The outgoing-buffer flush and common error paths are arranged differently.
 * The two acknowledgement paths preserve the six input words to 01EC5618. The PAL timer uses __pal, and the session and peer types are provisional shared views.
 * 0/15 checked references match at their offsets. 15/15 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EC4AB8 nonmatching/pal/net/func_01EC4AB8.c --diff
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

extern void func_01EABE78(s32 *out);
extern s32 func_01EC7D38(s32 session, s32 peer);
extern void func_01EAB2A0__pal(void *timer, u32 *out);
extern s32 func_01EAB270(void *timer);
extern s32 func_01EA9828(u8 *out, s32 value);
extern s32 func_01EC54F8(Session *session, SessionPeer *peer);
extern s32 func_01EC7368(SessionPeer *peer);
extern s32 func_01EA71C8(void *buffer, s32 *out);
extern s32 func_01EC7018(void *peer);
extern s32 func_01EA70F8(void *buffer, u8 *out, u32 size);

/* Process the peer's timers, pending acknowledgements and outgoing buffer. */
s32 func_01EC4AB8(Session *session, SessionPeer *peer)
{
    s8 keepalive = -0x5B;
    u8 acknowledgement[2];
    s32 pending = 0;
    u32 elapsed = 0;
    s32 needFlush = 0;
    s32 retry = 0;
    s32 state = session->state;
    s32 result;
    u8 *buffer;

    if (state == 8) {
        if ((session->f6D & 4) != 0 && peer->f00 == 0) {
            s32 ready = 0;
            func_01EABE78(&ready);
            if (ready != 0)
                func_01EC7D38((s32)session, (s32)peer);
        }
        if (peer->f30 != 0) {
            u32 *timer = peer->f34;
            func_01EAB2A0__pal(timer, &elapsed);
            if (elapsed > peer->f30) {
                result = func_01EC5618((s32)peer, 5, 0xFFFF, (u8 *)&keepalive, 1, 0x40);
                if (result != 0)
                    return result;
                func_01EAB270(timer);
                ++peer->f3C;
            }
        }
    } else if (state == 6 && peer->f00 == 1) {
        func_01EAB2A0__pal(session->f8C, &elapsed);
        if (elapsed >= 201) {
            result = func_01EC54F8(session, peer);
            if (result != 0)
                return result;
        }
    }

    if (peer->f44 != 0 && peer->f48 != 0xFFFF) {
        s32 kind;
        u8 *data;
        s32 size;
        if (peer->f48 != 0xFFFE) {
            func_01EA9828(acknowledgement, (u16)peer->f48);
            kind = 0x10;
            data = acknowledgement;
            size = 2;
        } else {
            kind = 0xF;
            data = NULL;
            size = 0;
        }
        result = func_01EC5618((s32)peer, kind, 0xFFFF, data, size, 0x40);
        if (result != 0)
            return result;
    }

    func_01EAB2A0__pal(peer->f20, &elapsed);
    buffer = peer->f6C;
    if (peer->f40 < elapsed || peer->f40 == 0 || peer->f44 != 0 || session->state != 8) {
        needFlush = 1;
        if (func_01EC7368(peer) != 0xCB2C)
            peer->f44 = 0;
        else
            retry = 1;
    }
    func_01EA71C8(buffer, &pending);
    if (pending == 0)
        return 0;
    if (needFlush) {
        result = func_01EC7018(peer);
        if (result != 0)
            return result;
        result = func_01EA70F8(buffer, NULL, 0);
        if (result != 0)
            return result;
    }
    if (retry && func_01EC7368(peer) != 0xCB2C)
        peer->f44 = 0;
    return 0;
}
