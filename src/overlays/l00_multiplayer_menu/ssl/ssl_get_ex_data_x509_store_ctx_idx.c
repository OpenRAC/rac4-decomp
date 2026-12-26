/* cflags: @ee29 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_dispatch_store_ex_index(s32, void *, s32, s32, s32);
extern s32 ssl_store_ctx_index[];
extern u8 str_ssl_for_verify_callback[];

/* Registers the extra-data index that ties an SSL object to a certificate verification context,
   the first time it is called. */
s32 ssl_get_ex_data_x509_store_ctx_idx(void) {
    if (ssl_store_ctx_index[0] < 0) {
        ssl_store_ctx_index[0] = ssl_dispatch_store_ex_index(0, str_ssl_for_verify_callback, 0, 0, 0);
    }
    return ssl_store_ctx_index[0];
}
