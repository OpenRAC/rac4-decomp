/* cflags: @ee32-040921 -O2 -G0 */
/*
 * PAL near match. SIZE ours 436 / disc 440.
 *
 * The frame size matches, but the result register, prologue scheduling and return path across buffer release differ.
 * When the callback path is enabled, the methods table must be initialized and its callbacks must fill the stack outputs. Retail copies the output after f48 even when the status reports failure. The 01EC78C8 identifier contract needs reconciliation.
 * 12/13 checked references match at their offsets. 1/1 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EC5328 nonmatching/pal/net/func_01EC5328.c --diff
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
#include "common.h"

typedef struct {
    u8 pad00[0x3C];
    u32 (*f3C)(s32 id, s32 target, u8 *payload, u32 length);
    u8 pad40[8];
    s32 (*f48)(s32 id, s32 target, u8 *first, u8 *second, u8 *out);
    u8 pad4C[0x2C];
    void (*f78)(u8 *first, u8 *second);
} ConnectionMethods;

extern ConnectionMethods *D_00168220;

extern s32 func_01EC54E0(s32 size);
extern s32 func_01EA9550(s32 *out, s64 size);
extern s32 func_01EA95C0(s32 *out);
extern s32 func_01EA9888(u8 *out, u32 value);
extern s32 func_01EA0208(void);
extern s32 func_01EC78C8(s32 id);
extern void *func_0011A370(void *out, const void *in, u32 size);
extern void *func_0011A518(void *out, s32 value, u32 size);

/* Set up and queue the session's connection record. */
s32 func_01EC5328(Session *session)
{
    u8 first[0x40];
    u8 second[0x40];
    u8 output[0x40];
    s32 address = 0;
    s32 result = 2;
    s32 callbackResult = 0;
    const u8 *data = session->f38;
    u32 dataSize = session->f3C;
    u32 size;
    u8 *cursor;

    if (session->f04 >= 2)
        goto done;
    size = func_01EC54E0(dataSize);
    result = func_01EA9550(&address, size);
    if (result != 0)
        goto done;
    cursor = (u8 *)address;
    func_01EA9888(cursor, session->f1C);
    cursor += 4;
    func_01EA9888(cursor, func_01EA0208());
    cursor += 4;
    if (func_01EC78C8(session->f00) != 0) {
        if (D_00168220 != NULL)
            D_00168220->f78(first, second);
        callbackResult = D_00168220->f48(session->f00 & 0x7FFFFFFF, 0xFFFF, first, second, output) == 0 ? 0 : 0xCB30;
        func_0011A370(cursor, output, sizeof(output));
    } else {
        func_0011A518(cursor, 0, sizeof(output));
    }
    cursor += sizeof(output);
    if (data != NULL && dataSize != 0)
        func_0011A370(cursor, data, dataSize);
    if (callbackResult == 0) {
        s32 kind = session->f04 == 0 ? 0 : 0x15;
        callbackResult = func_01EC5618((s32)session->active, kind, 0xFFFF, (u8 *)address, size, 0xC0);
    }
    result = callbackResult;
    if (address != 0)
        func_01EA95C0(&address);
done:
    return result;
}
