/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_glue_write(s32, u8 *, s32);
extern s32 tty_write_buffer_length[];
extern u8 *tty_write_buffer_cursor[];
extern u8 tty_write_buffer[];

/* Buffered character writer for descriptor fd: copies bytes into a 128-byte buffer and writes
   it out with libc_glue_write when full. With flag 1 it just flushes and returns the write
   result; otherwise returns the number of bytes taken, or 0 if a flush wrote nothing. */
s32 tty_buffered_write(s32 fd, u8 *buf, u32 length, s32 flag) {
    u32 i;

    if (flag == 1) {
        s32 r = libc_glue_write(fd, tty_write_buffer, tty_write_buffer_length[0]);
        tty_write_buffer_length[0] = 0;
        tty_write_buffer_cursor[0] = tty_write_buffer;
        return r;
    }
    for (i = 0; i < length; i++) {
        {
            *tty_write_buffer_cursor[0] = buf[i];
            tty_write_buffer_cursor[0] += 1;
            tty_write_buffer_length[0] += 1;
            if (tty_write_buffer_length[0] >= 128) {
                s32 r = libc_glue_write(fd, tty_write_buffer, tty_write_buffer_length[0]);
                tty_write_buffer_cursor[0] = tty_write_buffer;
                tty_write_buffer_length[0] = 0;
                if (r == 0) {
                    return 0;
                }
            }
        }
    }
    return i;
}
