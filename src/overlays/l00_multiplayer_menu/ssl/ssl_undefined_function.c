#include "common.h"
#include "names/levels.h"

// Call `ERR_put_error`(0x14, 0xC6, 0x22, 0, 0) and return 0.

extern void ERR_put_error(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* Reports that the function should not have been called and returns 0. */
s32 ssl_undefined_function(void *ssl) {
    ERR_put_error(0x14, 0xC6, 0x22, 0, 0);
    return 0;
}
