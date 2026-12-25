/* cflags: @ee32-040921 -O2 -G0 */
/* PAL near miss. BYTES 23/576 (15 words differ).
 * Check: python3 tools/check_func.py --version pal func_01EC4E30 nonmatching/pal/net/func_01EC4E30.c --diff */
#include "common.h"

typedef enum { STATE_0, STATE_1 } State1;
typedef enum { MODE_0, MODE_1, MODE_2 } Mode1;

typedef struct {
    s32 kind;
    s32 target;
    s32 flags;
    u32 length;
    s32 count;
    u8 data[0x200];
} SessionBatch;

typedef struct {
    Mode1 f00;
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
    State1 state;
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

extern u32 D_001695C4[];
extern Session **D_001695C8[];
extern s32 func_01EA9550(s32 *out, s64 size);
extern s32 func_01EA95C0(s32 *out);
extern void *func_0011A370(void *out, const void *in, u32 size);
extern s32 func_01EC3430(void);
extern SessionPeer *func_01EC4D48(u32 index, u32 receive, u32 transmit);
extern s32 func_01EC72E0(u32 size);

/* Allocates a session with its peers and hands its slot back in *out. */
s32 func_01EC4E30(u32 *out, u32 kind, u32 receive, u32 transmit)
{
    Session **table = NULL;
    Session *session;
    SessionPeer *peer;
    u32 slot = 0;
    u32 limit;
    s32 status;
    s32 result = 2;

    if (kind >= 2 || receive == 0 || transmit == 0) {
        goto done;
    }
    if (D_001695C4[0] != 0) {
        if (slot < D_001695C4[0]) {
            do {
                if (D_001695C8[0][slot] == NULL) {
                    break;
                }
                slot++;
            } while (slot < D_001695C4[0]);
        }
    }
    if (slot == D_001695C4[0]) {
        limit = slot + 10;
        table = NULL;
        status = func_01EA9550((s32 *)&table, (u32)(limit * sizeof(Session *)));
        if (status != 0) {
            result = status;
            goto done;
        }
        if (D_001695C8[0] != NULL) {
            func_0011A370(table, D_001695C8[0], D_001695C4[0] * sizeof(Session *));
            func_01EA95C0((s32 *)D_001695C8);
        }
        D_001695C4[0] = limit;
        D_001695C8[0] = table;
    }
    status = func_01EA9550((s32 *)&session, sizeof(Session));
    if (status != 0) {
        goto fail;
    }
    D_001695C8[0][slot] = session;
    session->f00 = slot;
    session->f04 = kind;
    session->f7C = func_01EC3430();
    session->state = 0;
    if (kind == 1) {
        receive >>= 1;
        transmit >>= 1;
    }
    if (receive < 0x248) {
        receive = 0x248;
    }
    if (transmit < 0x248) {
        transmit = 0x248;
    }
    if (kind == 0 || kind == 1) {
        peer = func_01EC4D48(slot, receive, transmit);
        if (peer == NULL) {
            result = 0x64;
            goto done;
        }
        peer->f00 = 0;
        peer->f0C = session->f7C;
        session->peers[0] = peer;
    }
    if (kind == 1) {
        peer = func_01EC4D48(slot, receive, transmit);
        if (peer == NULL) {
            result = 0x64;
            goto done;
        }
        peer->f00 = 1;
        peer->f0C = session->f7C;
        session->peers[1] = peer;
    }
    status = func_01EC72E0(receive);
    if (status != 0) {
        goto fail;
    }
    status = func_01EC72E0(transmit);
    if (status != 0) {
        goto fail;
    }
    *out = slot;
    session->state = 1;
    result = 0;
    goto done;
fail:
    result = status;
done:
    return result;
}
