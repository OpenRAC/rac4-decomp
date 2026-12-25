/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 D_0019C500[];
extern s32 D_0019C510[];
extern s32 D_0019C520[];
extern s32 D_0019C528[];
extern s32 D_0019C530[];
extern void libc_memset(void *, s32, s32);
extern s8 *func_0011A700(void *, s32);
extern void *web_copy_string(void *, const void *, s32);
extern s32 func_01EEDE74(u8 *buf, s32 size, s32 fmt, ...);
extern void assert_fail(char *arg0, s32 arg1);

/* Writes the stored cookies into buffer as one header line of name and value pairs. Returns 1,
   or 0 when they do not fit in the given size. */
s32 func_01EF00F8(s8 *jar, s8 *buffer, s32 buffer_size) {
    s8 *entry;
    s8 *cursor;
    s8 *value;
    s32 i;
    u32 left;

    if (jar[0x7EF] != 0) {
        assert_fail((char *)D_0019C500, 0x9D);
    }
    libc_memset(buffer, 0, buffer_size);
    entry = jar;
    i = 0;
    cursor = buffer;
    do {
        if (*entry != 0) {
            value = func_0011A700(entry, 0) + 1;
            if (value == 0 || *value == 0) {
                assert_fail((char *)D_0019C500, 0xA9);
            }
            if ((u32)(func_0011A700(value, 0) - entry + 2) > (u32)(buffer_size - (cursor - buffer))) {
                assert_fail((char *)D_0019C500, 0xB0);
                return 0;
            }
            left = buffer_size - (cursor - buffer);
            if (cursor == buffer) {
                web_copy_string(cursor, D_0019C510, buffer_size);
                cursor += 8;
            } else {
                web_copy_string(cursor, D_0019C520, left);
                cursor += 2;
            }
            cursor += func_01EEDE74((u8 *)cursor, buffer_size - (cursor - buffer), (s32)D_0019C528, entry, value);
        }
        i++;
        entry += 0x7F;
    } while ((u32)i < 0x10);
    if (cursor != buffer) {
        web_copy_string(cursor, D_0019C530, buffer_size - (cursor - buffer));
    }
    return 1;
}
