/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
s32 bio_socket_non_fatal_error_common(s32);                         /* extern */
s32 *net_errno_ptr_forward(s32);                        /* extern */

/* For a socket result of 0 or -1, reports whether the last error code means the operation should
   be retried; other results give 0. */
s32 bio_socket_should_retry(s32 result) {
    s32 failed;

    failed = (u32) (result + 1) < 2U;
    if (failed != 0) {
        return bio_socket_non_fatal_error_common(*net_errno_ptr_forward(failed));
    }
    return 0;
}
