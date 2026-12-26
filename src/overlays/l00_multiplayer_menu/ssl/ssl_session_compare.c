/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L39_004EC830 */

extern s32 libc_memcmp(void *, void *, s32);

/* Returns 0 when both records have the same id, length and payload. */
s32 ssl_session_compare(u8 *arg0, u8 *arg1) {
    if (*(s32 *)arg0 != *(s32 *)arg1 || *(s32 *)(arg0 + 0x44) != *(s32 *)(arg1 + 0x44)) {
        return 1;
    }
    return libc_memcmp(arg0 + 0x48, arg1 + 0x48, *(s32 *)(arg0 + 0x44));
}
