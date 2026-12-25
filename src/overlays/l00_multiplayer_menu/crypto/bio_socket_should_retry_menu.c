/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"
s32 func_L00_00541A18(s32);                         /* extern */
s32 *func_0011A1A0(s32);                        /* extern */

/* For a socket result of 0 or -1, returns whether the current error number means the operation
   should be retried. */
s32 bio_socket_should_retry_menu(s32 result) {
    s32 temp_a0;

    temp_a0 = (u32) (result + 1) < 2U;
    if (temp_a0 != 0) {
        return func_L00_00541A18(*func_0011A1A0(temp_a0));
    }
    return 0;
}
