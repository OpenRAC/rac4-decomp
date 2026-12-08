/* cflags: @ee32-040921 -O2 -G0 */
/*
 * PAL near match. SIZE ours 556 / disc 576.
 *
 * Conditional peer construction and the shared error exit still differ in branches and register allocation.
 * The table and count are external, and the constructor has a known PAL address. The caller must supply a valid output slot and supported buffer sizes.
 * 2/18 checked references match at their offsets. 16/16 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EC4E30 nonmatching/pal/net/func_01EC4E30.c --diff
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

extern u32 D_001695C4[];
extern Session **D_001695C8[];
extern s32 func_01EA9550(s32 *out, s64 size);
extern s32 func_01EA95C0(s32 *out);
extern void *func_0011A370(void *out, const void *in, u32 size);
extern s32 func_01EC3430(void);
extern SessionPeer *func_01EC4D48(u32 index, u32 receive, u32 transmit);
extern s32 func_01EC72E0(u32 size);

/* Allocate a session and prepare the requested peer buffers. */
s32 func_01EC4E30(u32 *out, u32 kind, u32 receive, u32 transmit)
{
    u32 slot = 0;
    s32 allocation = 0;
    s32 sessionAddress;
    Session *session;
    SessionPeer *peer;
    s32 result = 2;
    s32 twoPeers = kind < 2;

    if (!twoPeers || receive == 0 || transmit == 0)
        goto done;
    if (D_001695C4[0] != 0) {
        Session **entry = D_001695C8[0];
        while (*entry++ != NULL) {
            if (++slot >= D_001695C4[0])
                break;
        }
    }
    if (slot == D_001695C4[0]) {
        u32 limit = slot + 10;
        result = func_01EA9550(&allocation, (u32)(limit * sizeof(Session *)));
        if (result != 0)
            goto done;
        if (D_001695C8[0] != NULL) {
            func_0011A370((void *)allocation, D_001695C8[0], D_001695C4[0] * sizeof(Session *));
            func_01EA95C0((s32 *)D_001695C8);
        }
        D_001695C4[0] = limit;
        D_001695C8[0] = (Session **)allocation;
    }
    result = func_01EA9550(&sessionAddress, sizeof(*session));
    if (result != 0)
        goto done;
    session = (Session *)sessionAddress;
    D_001695C8[0][slot] = session;
    session->f00 = slot;
    session->f04 = kind;
    session->f7C = func_01EC3430();
    session->state = 0;
    if (kind == 1) {
        receive >>= 1;
        transmit >>= 1;
    }
    if (receive < 0x248)
        receive = 0x248;
    if (transmit < 0x248)
        transmit = 0x248;
    if ((u8)twoPeers != 0) {
        peer = func_01EC4D48(slot, receive, transmit);
        if (peer == NULL)
            return 0x64;
        peer->f00 = 0;
        session->peers[0] = peer;
        peer->f0C = session->f7C;
    }
    if (kind == 1) {
        peer = func_01EC4D48(slot, receive, transmit);
        if (peer == NULL)
            return 0x64;
        peer->f00 = kind;
        session->peers[1] = peer;
        peer->f0C = session->f7C;
    }
    result = func_01EC72E0(receive);
    if (result != 0)
        goto done;
    result = func_01EC72E0(transmit);
    if (result != 0)
        goto done;
    *out = slot;
    session->state = 1;
    result = 0;

done:
    return result;
}
