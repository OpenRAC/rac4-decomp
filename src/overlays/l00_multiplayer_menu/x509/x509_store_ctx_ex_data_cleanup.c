/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void sk_pop_free(s32, void *);
extern s32 x509_store_ctx_ex_data_methods[];
extern s32 x509_store_ctx_ex_data_count[];
extern void crypto_free_if_set(void);
extern void func_L00_0051A9E0(void);

// When `x509_store_ctx_ex_data_methods` is set, passes it and the address of `crypto_free_if_set` to `sk_pop_free`, clears both globals, and returns 1.
s32 x509_store_ctx_ex_data_cleanup(void) {
    if (x509_store_ctx_ex_data_methods[0] != 0) {
        sk_pop_free(x509_store_ctx_ex_data_methods[0], (u8 *)crypto_free_if_set);
        x509_store_ctx_ex_data_methods[0] = 0;
        x509_store_ctx_ex_data_count[0] = 0;
    }
    return 1;
}
