/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "net_address.h"
#include "network_diagnostic.h"
#include "network_string.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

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

extern void *libc_memset(void *, s32, u32);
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

/* Gets the 8-byte id of a name, from a numeric string or the name cache, and stores it at +0x88;
   otherwise starts a lookup that replies to net_lookup_on_reply. Returns the record at +0x80, or
   0 on an error state or a failed request. */
u8 *func_01EF51C0__pal(Type2 *request, char *name, s32 name_length, s32 *done) {
    U64P id;
    Type3 query;
    U64P server;
    s32 ok;
    s32 is_alpha;

    if (name == NULL || name_length == 0) {
        request->f0 = 3;
    }
    if (request->f0 != 0) {
        return NULL;
    }
    id.v = 0;
    is_alpha = func_01EEE000(name[0]);
    if (is_alpha == 0) {
        if (func_01EA8C68(&id, name) != 0) {
            assert_fail(D_0019C940, 0xE9);
        }
    }
    if (is_alpha == 0 || func_01F0833C(func_01F07FE4(), name, &id) != 0) {
        *done = 1;
        request->f88 = id.v;
    } else {
        web_copy_string(query.f0, name, 0x100);
        query.f108 = func_01EF505C;
        D_21DA34__pal = 0;
        libc_memset(&D_0016E550, 0, 0x88);
        ok = 0;
        if (func_01EA8DC8__pal(&server, 1, &ok) != 0) {
            assert_fail(D_0019C940, 0x106);
        }
        if (ok != 0) {
            query.f100 = server.v;
            web_copy_string(request->f38, name, 0x41);
            if (func_01EA7F50(&query) != 0) {
                return NULL;
            }
        }
        func_01EA7538();
    }
    return request->f80;
}
