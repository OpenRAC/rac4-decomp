/* SIZE ours 560 / disc 536.
 * The request layouts and result paths are present; the stack register allocation and polling branches differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_0015A538 nonmatching/core/func_0015A538.c --diff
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

extern u8 D_00172160[];
extern void func_0015B298(void), func_0015B2B8(void);
extern void func_0011A518(void *, s32, s32);
extern void func_00162698(void *);
extern void func_0015A028(void), func_0015A050(void);
extern void func_01EA2750(FullRequest *), func_01EA3348(ShortRequest *);
extern s32 func_01E9E360(FullRequest *, Reply *), func_01E9E428(ShortRequest *, Reply *);
extern s32 func_01E9E798(void), func_01E9E6B0(s32 *, s32);

s32 func_0015A538(const RequestData *data)
{
    FullRequest full;
    ShortRequest brief;
    Reply full_reply, brief_reply;
    s32 result, status, next, null_data;

    D_00172160[0x1681] = 0;
    if (*(s32 *)(D_00172160 + 0x258) == 1) {
        *(s32 *)(D_00172160 + 8) = 0;
        *(s32 *)D_00172160 = 7;
        return 0;
    }
    if (*(s32 *)D_00172160 >= 10)
        return 0;

    null_data = data == 0;
    if (!null_data) {
        func_0011A518(&full, 0, 0x164);
        func_01EA2750(&full);
        full.fC = *data;
        full.f8 = 2;
        full.fA4 = func_0015B298;
        full.fB4 = func_0015B2B8;
        full.f4 = 0x10;
        full.f160 = 0x8000;
        full.fAC = 0;
        full.fBC = 0;
        full.fC4 = 0;
        full.fC8 = 0;
        full.f15C = 0x8000;
        func_00162698(full.fD4);
        result = func_01E9E360(&full, &full_reply);
    } else {
        func_0011A518(&brief, 0, 0xC0);
        func_01EA3348(&brief);
        brief.f4 = func_0015B298;
        brief.f2C = 0x10;
        brief.f14 = 0;
        brief.f1C = 0;
        func_00162698(brief.f30);
        result = func_01E9E428(&brief, &brief_reply);
    }

    if (result)
        return 1;
    *(s32 *)(D_00172160 + 8) = null_data ? brief_reply.handle : full_reply.handle;
    func_0015A028();
    status = 2;
    *(s32 *)D_00172160 = 6;
    do {
        func_0015A050();
        result = func_01E9E798();
        if ((result && result != 12) || func_01E9E6B0(&status, *(s32 *)(D_00172160 + 8))) {
            *(s32 *)D_00172160 = 8;
            return 1;
        }
    } while (status == 2);
    next = status == 1 ? 7 : 8;
    *(s32 *)D_00172160 = next;
    return next != 7;
}
