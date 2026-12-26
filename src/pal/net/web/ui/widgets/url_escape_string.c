/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern s8 *url_escape_characters;
extern char str_http_utils_cpp[];
extern char url_escape_byte_format[];
extern s8 *libc_strchr(s8 *, s32);
extern u32 libc_strlen(s8 *);
extern s32 web_format_string_bounded(u8 *, s32, char *, ...);
extern void assert_fail(char *, s32);

u32 url_escape_string(s8 *src, u8 *dst, u32 size) {
    u32 count;
    u32 len;
    u32 i;

    if (src == NULL || dst == NULL) {
        assert_fail(str_http_utils_cpp, 0x35);
    }
    count = 0;
    len = libc_strlen(src);
    i = 0;
    if (len >= size) {
        assert_fail(str_http_utils_cpp, 0x3B);
    }
    for (; count < size && i < len && src[i] != 0; i++) {
        if (libc_strchr(url_escape_characters, src[i]) != NULL) {
            count += web_format_string_bounded(dst + count, size - count, url_escape_byte_format, src[i]);
        } else {
            dst[count++] = src[i];
        }
        if (count >= size) {
            assert_fail(str_http_utils_cpp, 0x4A);
        }
    }
    dst[count] = 0;
    return count;
}
