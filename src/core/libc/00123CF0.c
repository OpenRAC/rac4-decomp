/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

extern s32 libc_glue_write(s32, u8 *, s32);
extern s32 D_00164218_[];
extern u8 *D_0016421C_[];
extern u8 D_1A52B0[];

/* Same buffered writer as tty_buffered_write with its own 128-byte buffer: flushes when full or
   when flag is 1, returning the number of bytes taken or the flush result. */
s32 func_00123CF0(s32 fd, u8 *buf, u32 length, s32 flag) {
    u32 i;

    if (flag == 1) {
        s32 r = libc_glue_write(fd, D_1A52B0, D_00164218_[0]);
        D_00164218_[0] = 0;
        D_0016421C_[0] = D_1A52B0;
        return r;
    }
    for (i = 0; i < length; i++) {
        {
            *D_0016421C_[0] = buf[i];
            D_0016421C_[0] += 1;
            D_00164218_[0] += 1;
            if (D_00164218_[0] >= 128) {
                s32 r = libc_glue_write(fd, D_1A52B0, D_00164218_[0]);
                D_0016421C_[0] = D_1A52B0;
                D_00164218_[0] = 0;
                if (r == 0) {
                    return 0;
                }
            }
        }
    }
    return i;
}
