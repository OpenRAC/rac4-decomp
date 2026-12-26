/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 rt_crypto_api_install();

/* Calls `rt_crypto_api_install`, probably installing the client key operations, and returns 0. */
s32 rt_register_crypto(void) {
    rt_crypto_api_install();
    return 0;
}
