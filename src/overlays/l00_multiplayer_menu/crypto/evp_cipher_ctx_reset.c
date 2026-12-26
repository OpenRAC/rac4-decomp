/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern void func_004FAD28(s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc(s32);

// Reset the buffers and resize the scratch block to match the source object.
s32 evp_cipher_ctx_reset(u8 *arg0) {
    s32 *src;
    *(s32 *)(arg0 + 8) = 0;
    *(s32 *)(arg0 + 4) = 1;
    libc_memset(arg0 + 0xC, 0, 0x20);
    libc_memset(arg0 + 0x2C, 0, 0x20);
    libc_memset(arg0 + 0x4C, 0, 0x20);
    src = *(s32 **)arg0;
    *(s32 *)(arg0 + 0x6C) = 0;
    if (src != 0) {
        if (*(s32 *)(arg0 + 0x74) != src[7]) {
            if (*(void **)(arg0 + 0x78) != 0) {
                libc_memset(*(void **)(arg0 + 0x78), 0, *(s32 *)(arg0 + 0x74));
                func_004FAD28(*(s32 *)(arg0 + 0x78));
                src = *(s32 **)arg0;
            }
            *(void **)(arg0 + 0x78) = crypto_malloc(src[7]);
            if (*(void **)(arg0 + 0x78) == 0) {
                ERR_put_error(6, 0x6C, 0x21, 0, 0);
                return 0;
            }
            *(s32 *)(arg0 + 0x74) = (*(s32 **)arg0)[7];
        }
    }
    if (*(void **)(arg0 + 0x78) != 0) {
        libc_memset(*(void **)(arg0 + 0x78), 0, *(s32 *)(arg0 + 0x74));
    }
    *(s32 *)(arg0 + 0x80) = 0;
    *(s64 *)(arg0 + 0x88) = 0;
    return 1;
}
