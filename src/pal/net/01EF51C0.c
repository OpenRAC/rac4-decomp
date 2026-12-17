/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "net_address.h"
#include "network_diagnostic.h"
#include "network_string.h"

typedef struct {
    u64 v;
} __attribute__((packed)) U64P;

typedef struct {
    s32 f0[0x22];
} Type1;

typedef struct {
    s32 f0;
    u8 pad4[0x34];
    char f38[0x48];
    u8 f80[8];
    u64 f88;
} Type2;

typedef struct {
    char f0[0x100];
    u64 f100;
    void (*f108)(Type1 *);
} Type3;

extern void *func_0011A518(void *, s32, u32);
extern s32 func_01EA7538(void);
extern s32 func_01EA7F50(Type3 *);
/* The PAL thunk forwards a0 through a2 to the callback in slot 0x68. */
extern s32 func_01EA8DC8__pal(void *out, s32 count, s32 *used);
extern s32 func_01EEE000(u32 x);
extern void func_01EF505C(Type1 *src);
extern void *func_01F07FE4(void);
extern s32 func_01F0833C(char *arg0, const void *arg1, U64P *arg2);
extern char D_0019C940[];
extern Type1 D_0016E550;
/* PAL network flag at 0x21DA34, distinct from the US display state. */
extern s32 D_21DA34__pal;

/* Gets the 8-byte id of a name (parsed with func_01EA8C68 unless it starts with a letter, else looked up with
 * func_01F0833C) and stores it at +0x88; when not found, starts a request with func_01EF505C as its callback.
 * Returns arg0 + 0x80, or 0 when arg0 is in an error state or func_01EA7F50 fails. */
u8 *func_01EF51C0__pal(Type2 *arg0, char *arg1, s32 arg2, s32 *arg3) {
    U64P id;
    Type3 req;
    U64P addr;
    s32 ok;
    s32 is_alpha;

    if (arg1 == NULL || arg2 == 0) {
        arg0->f0 = 3;
    }
    if (arg0->f0 != 0) {
        return NULL;
    }
    id.v = 0;
    is_alpha = func_01EEE000(arg1[0]);
    if (is_alpha == 0) {
        if (func_01EA8C68(&id, arg1) != 0) {
            func_01F0C090(D_0019C940, 0xE9);
        }
    }
    if (is_alpha == 0 || func_01F0833C(func_01F07FE4(), arg1, &id) != 0) {
        *arg3 = 1;
        arg0->f88 = id.v;
    } else {
        func_01EEDCD0(req.f0, arg1, 0x100);
        req.f108 = func_01EF505C;
        D_21DA34__pal = 0;
        func_0011A518(&D_0016E550, 0, 0x88);
        ok = 0;
        if (func_01EA8DC8__pal(&addr, 1, &ok) != 0) {
            func_01F0C090(D_0019C940, 0x106);
        }
        if (ok != 0) {
            req.f100 = addr.v;
            func_01EEDCD0(arg0->f38, arg1, 0x41);
            if (func_01EA7F50(&req) != 0) {
                return NULL;
            }
        }
        func_01EA7538();
    }
    return arg0->f80;
}
