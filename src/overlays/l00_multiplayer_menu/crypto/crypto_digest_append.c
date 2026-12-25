#include "common.h"
#include "names/levels.h"

// In state 3 call func_L00_0051B208 on +0x1C, else `evp_digest_update` on its +0x4; return 0.

typedef struct Type2 {
    char _p0[0x4];
    s32 f4;
} Type2;

typedef struct Type1 {
    char _p0[0x14];
    s32 f14;
    char _p18[0x1C - 0x18];
    Type2 * f1C;
} Type1;

extern void func_L00_0051B208(Type2 *arg0);
extern void evp_digest_update(s32 arg0, s32 arg1, s32 arg2);

/* Feeds len bytes of data to the operation's HMAC (mode 3) or digest and returns 0. */
s32 crypto_digest_append(Type1 *operation, s32 data, s32 len) {
    if (operation->f14 == 3) {
        func_L00_0051B208(operation->f1C);
    } else {
        evp_digest_update(operation->f1C->f4, data, len);
    }
    return 0;
}
