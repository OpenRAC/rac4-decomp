#include "common.h"
#include "names/levels.h"

// Call `ERR_put_error`(0x10, 0x6D, 0xE, 0, 0) and return 0.

extern void ERR_put_error(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* Records error 0x10/0x6D/0xE and returns 0; probably a socket BIO control that is not
   supported. */
s32 bio_socket_control_unsupported(void) {
    ERR_put_error(0x10, 0x6D, 0xE, 0, 0);
    return 0;
}
