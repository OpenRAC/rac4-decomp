/* cflags: @ee32-040921 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: SIZE ours 384 / disc 376.
 *
 * The previous PAL draft had the same size verdict and treated the callback table address as a
 * PAL-native name. This draft uses the corroborated canonical table symbol.
 *
 * Best completed candidate p2.c, SIZE 384/376. The adjacent EE296 profile changes compiler
 * family without closing the eight-byte gap. Explicit flag normalization and remainder
 * expression also leave the same size, with a different register order. p3 tests keeping one
 * output cursor from initial fill through header and payload, and uses canonical D_001681A0
 * per exact 01EC7878's PAL GOT load from 0x00168220. Check the callback's four-argument ABI
 * across both uses and prove caller size bounds for the 72-byte local record before adopting.
 * p3.c also produced 384/376, but not identical bytes, with a different temporary ordering.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EC7920 nonmatching/pal/net/func_01EC7920.c --diff
 */
/*
 * PAL near match. SIZE ours 384 / disc 376.
 *
 * Saved-register order and optional metadata handling use different conditions and temporaries.
 * The caller must keep the payload and any rounded extension within the 0x48-byte record. The callback owner and four-argument dispatch interface remain shared contracts.
 * 0/10 checked references match at their offsets. 9/10 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EC7920 nonmatching/pal/net/func_01EC7920.c --diff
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

extern ConnectionMethods *D_001681A0;

extern void *func_0011A370(void *out, const void *in, u32 size);
extern void *func_0011A518(void *out, s32 value, u32 size);
extern s32 func_01EC7878(s32 id);
extern s32 func_01EA97E0(u8 *out, s32 value);
extern s32 func_01EA9828(u8 *out, s32 value);
extern s32 func_01EA9888(u8 *out, u32 value);
extern s32 func_01EC6F70(s32 peer, s32 buffer, s32 size, u32 timeout);

/* Assemble the connection record and dispatch it with a timeout. */
s32 func_01EC7920(s32 handle, void *data, s32 length, s32 kind)
{
    SessionPeer *peer = (SessionPeer *)handle;
    u8 record[0x48];
    u8 *payload = record;
    u32 size = length;
    s32 code;
    s32 extra;
    s32 header;

    func_0011A518(payload, 0, sizeof(record));
    code = func_01EC7878(peer->f08);
    extra = code != 0;
    if (size == 0)
        extra = 0;
    if (extra != 0 && peer->f0C != 1)
        return 0xCB31;

    kind &= 0x7F;
    header = 3;
    if (extra != 0)
        kind |= 0x80;
    func_01EA97E0(payload, (u8)kind);
    func_01EA9828(payload + 1, (u16)size);
    payload += 3;
    if (extra != 0) {
        payload += 4;
        header = 7;
    }
    if (size != 0)
        func_0011A370(payload, data, size);
    if (extra != 0) {
        if ((code & 0xE0000000U) == 0xE0000000U) {
            u32 rounded = size + 0x3F;
            rounded -= rounded & 0x3FU;
            if (size < rounded) {
                func_0011A518(payload + size, 0, rounded - size);
                size = rounded;
            }
        }
        func_01EA9888(payload - 4, D_001681A0->f3C(peer->f08 & 0x7FFFFFFF, 0xFFFF, payload, size));
    }
    return func_01EC6F70(handle, (s32)record, header + size, 10000);
}
