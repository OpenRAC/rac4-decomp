/* cflags: @ee296 -Os -G0 -mno-split-addresses @eeas */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char str_http_utils_cpp[];
extern char url_escape_byte_format[];
extern char *url_escape_characters;
extern s32 libc_strlen(char *);
extern char *libc_strchr(char *, s32);
extern s32 web_format_string_bounded(u8 *buf, s32 size, s32 fmt, ...);
extern void assert_fail(const char *, s32);

/* Copies a string into a buffer, writing the characters of a given set in escaped form; returns the length written. */
u32 url_escape_string(char *src, char *dst, u32 size)
{
    u32 n;
    u32 i;
    u32 len;

    if (src == NULL || dst == NULL) {
        assert_fail(str_http_utils_cpp, 0x35);
    }
    n = 0;
    len = libc_strlen(src);
    i = 0;
    if (len >= size) {
        assert_fail(str_http_utils_cpp, 0x3B);
    }
    for (; n < size && i < len && src[i] != 0; i++) {
        if (libc_strchr(url_escape_characters, src[i])) {
            n += web_format_string_bounded((u8 *)dst + n, size - n, (s32)url_escape_byte_format, src[i]);
        } else {
            dst[n] = src[i];
            n++;
        }
        if (n >= size) {
            assert_fail(str_http_utils_cpp, 0x4A);
        }
    }
    dst[n] = 0;
    return n;
}
