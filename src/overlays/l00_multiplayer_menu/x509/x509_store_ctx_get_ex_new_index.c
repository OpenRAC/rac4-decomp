/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L39_004F1CE0 */

extern void *x509_store_ctx_ex_data_methods;
extern s32 x509_store_ctx_ex_data_count;
extern s32 crypto_set_ex_index(s32, void **, s32, void *, void *, void *, void *);

/* Registers a new extra-data slot for verification contexts with the given callbacks and returns
   its index. */
s32 X509_STORE_CTX_get_ex_new_index(s32 argl, void *argp, void *new_func, void *dup_func, void *free_func) {
    x509_store_ctx_ex_data_count++;
    return crypto_set_ex_index(x509_store_ctx_ex_data_count - 1, &x509_store_ctx_ex_data_methods, argl, argp, new_func, dup_func, free_func);
}
