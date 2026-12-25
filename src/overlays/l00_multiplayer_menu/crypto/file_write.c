/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern u32 libc_fwrite(void *buf, u32 size, u32 count, s32 fp);

/* Write length bytes from buffer to the file; return length on success, else 0. */
s32 file_write(void *bio, s32 buffer, s32 length) {
    s32 count = 0;
    if (*(s32 *)((u8 *)bio + 0xC) != 0 && buffer != 0) {
        count = libc_fwrite((void *)buffer, length, 1, *(s32 *)((u8 *)bio + 0x20)) != 0 ? length : 0;
    }
    return count;
}
