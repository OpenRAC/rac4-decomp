/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 str_ccookie_cpp[];
extern s32 str_cookie[];
extern s32 cookie_header_pair_separator[];
extern s32 cookie_header_pair_format[];
extern s32 cookie_header_line_end[];
extern void libc_memset(void *, s32, s32);
extern s8 *libc_strchr(void *, s32);
extern void *web_copy_string(void *, const void *, s32);
extern s32 web_format_string_bounded(u8 *buf, s32 size, s32 fmt, ...);
extern void assert_fail(char *arg0, s32 arg1);

/* Writes the stored cookies into buffer as one header line of name and value pairs. Returns 1,
   or 0 when they do not fit in the given size. */
s32 cookie_jar_format_header(s8 *jar, s8 *buffer, s32 buffer_size) {
    s8 *entry;
    s8 *cursor;
    s8 *value;
    s32 i;
    u32 left;

    if (jar[0x7EF] != 0) {
        assert_fail((char *)str_ccookie_cpp, 0x9D);
    }
    libc_memset(buffer, 0, buffer_size);
    entry = jar;
    i = 0;
    cursor = buffer;
    do {
        if (*entry != 0) {
            value = libc_strchr(entry, 0) + 1;
            if (value == 0 || *value == 0) {
                assert_fail((char *)str_ccookie_cpp, 0xA9);
            }
            if ((u32)(libc_strchr(value, 0) - entry + 2) > (u32)(buffer_size - (cursor - buffer))) {
                assert_fail((char *)str_ccookie_cpp, 0xB0);
                return 0;
            }
            left = buffer_size - (cursor - buffer);
            if (cursor == buffer) {
                web_copy_string(cursor, str_cookie, buffer_size);
                cursor += 8;
            } else {
                web_copy_string(cursor, cookie_header_pair_separator, left);
                cursor += 2;
            }
            cursor += web_format_string_bounded((u8 *)cursor, buffer_size - (cursor - buffer), (s32)cookie_header_pair_format, entry, value);
        }
        i++;
        entry += 0x7F;
    } while ((u32)i < 0x10);
    if (cursor != buffer) {
        web_copy_string(cursor, cookie_header_line_end, buffer_size - (cursor - buffer));
    }
    return 1;
}
