/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

extern s32 libc_glue_write(s32, u8 *, s32);
extern s32 D_00164210_[];
extern u8 *D_00164214_[];
extern u8 D_1A5230[];

/* Buffered character writer for descriptor fd: copies bytes into a 128-byte buffer and writes
   it out with libc_glue_write when full. With flag 1 it just flushes and returns the write
   result; otherwise returns the number of bytes taken, or 0 if a flush wrote nothing. */
s32 func_00122920(s32 fd, u8 *buf, u32 length, s32 flag) {
    u32 i;

    if (flag == 1) {
        s32 r = libc_glue_write(fd, D_1A5230, D_00164210_[0]);
        D_00164210_[0] = 0;
        D_00164214_[0] = D_1A5230;
        return r;
    }
    for (i = 0; i < length; i++) {
        {
            *D_00164214_[0] = buf[i];
            D_00164214_[0] += 1;
            D_00164210_[0] += 1;
            if (D_00164210_[0] >= 128) {
                s32 r = libc_glue_write(fd, D_1A5230, D_00164210_[0]);
                D_00164214_[0] = D_1A5230;
                D_00164210_[0] = 0;
                if (r == 0) {
                    return 0;
                }
            }
        }
    }
    return i;
}
