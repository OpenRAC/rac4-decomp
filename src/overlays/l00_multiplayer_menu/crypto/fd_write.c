/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/levels.h"

s32 *func_0011A1A0(void);
s32 func_0012BBF0(s32, s32, s32);
void func_004F7210(void *);
s32 func_005419D8(s32);
void bio_reset_retry_flags(void *);
/* Writes to the stream's descriptor, clearing the error number first, and marks the stream for
   retry when the error is temporary. Returns the write result. */
s32 fd_write(void *bio, s32 buffer, s32 length) {
    s32 count;
    *func_0011A1A0() = 0;
    count = func_0012BBF0(*(s32 *)((u8 *)bio + 0x1C), buffer, length);
    bio_reset_retry_flags(bio);
    if (count <= 0 && func_005419D8(count) != 0) {
        func_004F7210(bio);
    }
    return count;
}
