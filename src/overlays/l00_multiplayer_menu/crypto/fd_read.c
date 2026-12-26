/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

s32 *libc_errno_ptr(void);
s32 sceRead(s32, s32, s32);
s32 func_005419D8(s32);
void bio_mark_read_retry(void *);
void bio_reset_retry_flags(void *);
/* Reads from the stream's descriptor, clearing the error number first, and marks the stream for
   retry when the error is temporary. Returns the read result. */
s32 fd_read(void *bio, s32 buffer, s32 length) {
    s32 count = 0;
    if (buffer != 0) {
        *libc_errno_ptr() = 0;
        count = sceRead(*(s32 *)((u8 *)bio + 0x1C), buffer, length);
        bio_reset_retry_flags(bio);
        if (count <= 0 && func_005419D8(count) != 0) {
            bio_mark_read_retry(bio);
        }
    }
    return count;
}
