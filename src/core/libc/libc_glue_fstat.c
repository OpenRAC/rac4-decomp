/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

/* Fills a file status block for a character device: mode 0x2000 at offset 4 and zero at offset
   0x48. Returns 0. */
s32 libc_glue_fstat(s32 fd, u8 *status) {
    *(s64 *)(status + 0x48) = 0;
    *(s32 *)(status + 4) = 0x2000;
    return 0;
}
