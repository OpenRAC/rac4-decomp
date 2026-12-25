/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

s32 evp_digest_update(s32);
/* Updates the HMAC's inner digest context with the incoming data. */
void func_L00_0051B208(char *ctx) {
    evp_digest_update(*(s32 *)(ctx+4));
}
