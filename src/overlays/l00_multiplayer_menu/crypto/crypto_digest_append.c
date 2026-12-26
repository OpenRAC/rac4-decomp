#include "common.h"
#include "names/levels.h"

// In state 3 call `hmac_update` on +0x1C, else `evp_digest_update` on its +0x4; return 0.

typedef struct DigestState {
    char _p0[0x4];
    s32 digest_context;
} DigestState;

typedef struct CryptoOperation {
    char _p0[0x14];
    s32 mode;
    char _p18[0x1C - 0x18];
    DigestState * digest_state;
} CryptoOperation;

extern void hmac_update(DigestState *arg0);
extern void evp_digest_update(s32 arg0, s32 arg1, s32 arg2);

/* Feeds len bytes of data to the operation's HMAC (mode 3) or digest and returns 0. */
s32 crypto_digest_append(CryptoOperation *operation, s32 data, s32 len) {
    if (operation->mode == 3) {
        hmac_update(operation->digest_state);
    } else {
        evp_digest_update(operation->digest_state->digest_context, data, len);
    }
    return 0;
}
