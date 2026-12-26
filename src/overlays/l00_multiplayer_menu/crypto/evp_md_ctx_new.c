/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/levels.h"

extern void func_004FAD28(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *crypto_malloc(s32);
extern s32 evp_md_ctx_set_data_size(void *);

/* Allocates and initializes a 0x10-byte digest context. Returns null and records an error on
   failure. */
void *evp_md_ctx_new(void) {
    u8 *ctx;
    u8 *memory;

    ctx = crypto_malloc(0x10);
    memory = ctx;
    if (ctx != NULL) {
        *(s32 *)(ctx + 0x0) = 0;
        *(s32 *)(ctx + 0xC) = 0;
        *(s32 *)(ctx + 0x8) = 0;
        if (evp_md_ctx_set_data_size(ctx) != 0) {
            return ctx;
        }
    }
    if (memory != NULL) {
        func_004FAD28(memory);
    }
    ERR_put_error(6, 0x75, 0x21, 0, 0);
    return NULL;
}
