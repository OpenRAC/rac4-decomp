/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_glue_write(s32, u8 *, s32);
extern s32 tty_printf_buffer_length[];
extern u8 *tty_printf_buffer_cursor[];
extern u8 tty_iprintf_write_buffer[];

/* Same buffered writer as tty_buffered_write with its own 128-byte buffer: flushes when full or
   when flag is 1, returning the number of bytes taken or the flush result. */
s32 tty_buffered_write_iprintf(s32 fd, u8 *buf, u32 length, s32 flag) {
    u32 i;

    if (flag == 1) {
        s32 r = libc_glue_write(fd, tty_iprintf_write_buffer, tty_printf_buffer_length[0]);
        tty_printf_buffer_length[0] = 0;
        tty_printf_buffer_cursor[0] = tty_iprintf_write_buffer;
        return r;
    }
    for (i = 0; i < length; i++) {
        {
            *tty_printf_buffer_cursor[0] = buf[i];
            tty_printf_buffer_cursor[0] += 1;
            tty_printf_buffer_length[0] += 1;
            if (tty_printf_buffer_length[0] >= 128) {
                s32 r = libc_glue_write(fd, tty_iprintf_write_buffer, tty_printf_buffer_length[0]);
                tty_printf_buffer_cursor[0] = tty_iprintf_write_buffer;
                tty_printf_buffer_length[0] = 0;
                if (r == 0) {
                    return 0;
                }
            }
        }
    }
    return i;
}
