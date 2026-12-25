/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"

extern void crypto_method_init(s32, s32, s32, s32, s32);
extern s32 crypto_method_generate_key(s32, s32);

/* Initializes the key method on first use and returns 1 if key generation succeeds. */
s32 dh_generate_key(u8 *dh) {
    s32 flags = *(s32 *)(dh + 0x14);
    if (!(flags & 0x100)) {
        *(s32 *)(dh + 0x14) = flags | 0x100;
        crypto_method_init(*(s32 *)(dh + 0xC), *(s32 *)(dh + 8), *(s32 *)(dh + 4), 0, 0);
    }
    return crypto_method_generate_key(*(s32 *)(dh + 0xC), 0) == 0;
}
