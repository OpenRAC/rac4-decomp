/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_memset(void *, s32, s32);
extern void *crypto_malloc(s32);
extern void bn_mont_ctx_init(void *);
/* Allocates an engine object with an embedded Montgomery context, stores it through arg1 and
   returns 0, or 1 if allocation fails. */
s32 modexp_engine_new(s32 method, s32 *out_engine) {
    u8 *engine = crypto_malloc(0x78);
    u8 *mont;
    if (engine == 0) return 1;
    libc_memset(engine, 0, 0x20);
    mont = engine + 0x20;
    *(s32 *)(engine + 0) = method;
    *(u8 **)(engine + 0x10) = mont;
    bn_mont_ctx_init(mont);
    *(s32 *)(engine + 0x14) = 0;
    *(s32 *)(engine + 0x18) = 0;
    *out_engine = (s32)engine;
    return 0;
}
