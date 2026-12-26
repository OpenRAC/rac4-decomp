/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct HmacContext {
    s32 f0;
    s32 digest_context;
} HmacContext;

typedef struct DigestOperation {
    u8 pad0[0x14];
    s32 digest_type;
    s32 pad18;
    HmacContext *hmac;
} DigestOperation;

extern void evp_digest_final();
extern s32 hmac_final();

/* type 3 returns 10001 when the check on the child passes; other types forward to the child */
s32 crypto_digest_finish(DigestOperation *arg0) {
    s32 result;

    result = 0;
    if (arg0->digest_type == 3) {
        if (hmac_final(arg0->hmac) == 0) {
            result = 0x2711;
        }
    } else {
        evp_digest_final(arg0->hmac->digest_context);
    }
    return result;
}
