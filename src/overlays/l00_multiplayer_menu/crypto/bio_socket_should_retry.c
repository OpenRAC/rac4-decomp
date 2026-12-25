/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
s32 func_L00_00506068(s32);                         /* extern */
s32 *func_L00_00566230(s32);                        /* extern */

/* For a socket result of 0 or -1, reports whether the last error code means the operation should
   be retried; other results give 0. */
s32 bio_socket_should_retry(s32 result) {
    s32 failed;

    failed = (u32) (result + 1) < 2U;
    if (failed != 0) {
        return func_L00_00506068(*func_L00_00566230(failed));
    }
    return 0;
}
