/* PAL SCES_532.85 near miss. BYTES 20/536 (17 words differ).
 * First differing words at +0xC, +0x14, +0x1C, +0x20.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_0015A568 nonmatching/pal/core/func_0015A568.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad[8];
    s32 handle;
    u8 rest[4];
} Reply;

typedef struct {
    u8 bytes[24];
} RequestData;

typedef void (*Callback)(void);

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    RequestData fC;
    u8 pad24[0xA4 - 0x24];
    Callback fA4;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    Callback fB4;
    s32 fB8;
    s32 fBC;
    s32 fC0;
    s32 fC4;
    s32 fC8;
    u8 padCC[0xD4 - 0xCC];
    u8 fD4[0x15C - 0xD4];
    s32 f15C;
    s32 f160;
    u8 tail[12];
} FullRequest;

typedef struct {
    s32 f0;
    Callback f4;
    u8 pad8[0xC];
    s32 f14;
    s32 f18;
    s32 f1C;
    u8 pad20[0xC];
    s32 f2C;
    u8 f30[0x90];
} ShortRequest;

extern struct {
    s32 state, pad, handle;
    u8 rest[0x24C];
    s32 mode;
    u8 gap[0x1425];
    u8 flag;
} D_001721E0;
extern void func_0015B2A8(void), func_0015B2C8(void);
extern void *func_0011A518(void *, s32, s32);
extern void func_001626A0(void *);
extern void func_0015A058(void), func_0015A080(void);
extern s32 func_01EA2750(FullRequest *), func_01EA3348(ShortRequest *);
extern s32 func_01E9E360(FullRequest *, Reply *), func_01E9E428(ShortRequest *, Reply *);
extern s32 func_01E9E798(void), func_01E9E6B0(s32 *, s32);

s32 func_0015A568(const RequestData *data) {
    FullRequest full;
    ShortRequest brief;
    Reply full_reply, brief_reply;
    s32 result, status, next, null_data;

    D_001721E0.flag = 0;
    if (D_001721E0.mode == 1) {
        D_001721E0.handle = 0;
        D_001721E0.state = 7;
        return 0;
    }
    if (D_001721E0.state >= 10)
        return 0;

    null_data = data == 0;
    if (!null_data) {
        func_0011A518(&full, 0, 0x164);
        func_01EA2750(&full);
        full.fC = *data;
        full.f8 = 2;
        full.fA4 = func_0015B2A8;
        full.fB4 = func_0015B2C8;
        full.f4 = 0x10;
        full.fAC = 0;
        full.fBC = 0;
        full.fC4 = 0;
        full.fC8 = 0;
        full.f160 = full.f15C = 0x8000;
        func_001626A0(full.fD4);
    }
    if (null_data) {
        func_0011A518(&brief, 0, 0xC0);
        func_01EA3348(&brief);
        brief.f4 = func_0015B2A8;
        brief.f2C = 0x10;
        brief.f14 = 0;
        brief.f1C = 0;
        func_001626A0(brief.f30);
        result = func_01E9E428(&brief, &brief_reply);
        goto submitted;
    }
    result = func_01E9E360(&full, &full_reply);
submitted:

    if (result)
        return 1;
    D_001721E0.handle = null_data ? brief_reply.handle : full_reply.handle;
    func_0015A058();
    status = 2;
    D_001721E0.state = 6;
    do {
        func_0015A080();
        result = func_01E9E798();
        if (result && result != 12)
            goto fail;
        if (func_01E9E6B0(&status, D_001721E0.handle))
            goto fail;
    } while (status == 2);
    if (status == 1) {
        next = 7;
        result = 0;
    } else {
    fail:
        next = 8;
        result = 1;
    }
    D_001721E0.state = next;
    return result;
}
