/* cflags: @ee29 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
s32 bio_socket_non_fatal_error_menu(s32);                         /* extern */
s32 *libc_errno_ptr(s32);                        /* extern */

/* For a socket result of 0 or -1, returns whether the current error number means the operation
   should be retried. */
s32 bio_socket_should_retry_menu(s32 result) {
    s32 temp_a0;

    temp_a0 = (u32) (result + 1) < 2U;
    if (temp_a0 != 0) {
        return bio_socket_non_fatal_error_menu(*libc_errno_ptr(temp_a0));
    }
    return 0;
}
