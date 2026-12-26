/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_strlen(u8 *);
extern s32 libc_strcspn(s8 *, void *);
extern s32 file_lseek(s32, s32, s32);
extern s32 sceRead(s32, void *, s32);
extern s8 fd_gets_newline_chars[];

/* Reads one line from the stream's descriptor into buffer, cuts it after the first newline, seeks
   back past the unused bytes and returns the line length. */
s32 fd_gets(void *bio, s8 *buffer, s32 size) {
    s32 line_end;
    s32 start_offset;
    s32 length = 0;

    *buffer = 0;
    if (size <= 0) {
        return 0;
    }
    start_offset = file_lseek(*(s32 *)((u8 *)bio + 0x1C), 0, 1);
    if (start_offset == -1) {
        return 0;
    }
    if (sceRead(*(s32 *)((u8 *)bio + 0x1C), buffer, size - 1) <= 0) {
        return 0;
    }
    line_end = libc_strcspn(buffer, fd_gets_newline_chars);
    if (buffer[line_end] == 10) {
        line_end++;
    }
    buffer[line_end] = 0;
    if (*buffer != 0) {
        length = libc_strlen(buffer);
    }
    return (~file_lseek(*(s32 *)((u8 *)bio + 0x1C), start_offset + line_end, 0) == 0) ? 0 : length;
}
