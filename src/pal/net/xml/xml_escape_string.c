/* cflags: @ee296 -Os -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern u32 libc_strlen(const char *);
extern void *xml_pool_alloc(s32 a0, u32 n);
extern char str_amp_2[];
extern char str_apos_2[];
extern char str_quot_2[];
extern char xml_escape_less_than_text[];
extern char xml_escape_greater_than_text[];

/* Returns src with & ' " < > replaced by XML entities, in a buffer from heap (src itself if nothing changes). */
char *xml_escape_string(s32 heap, char *src, u32 len) {
    u32 i;
    u32 n;
    u32 j;
    char *buf;

    if (src == 0 || heap == 0) {
        return 0;
    }
    if (len == -1) {
        len = libc_strlen(src);
    }
    n = len;
    for (i = 0; i < len; i++) {
        switch (src[i]) {
        case '&':
            n += 4;
            break;
        case '<':
        case '>':
            n += 3;
            break;
        case '"':
        case '\'':
            n += 5;
            break;
        }
    }
    if (len == n) {
        return src;
    }
    buf = xml_pool_alloc(heap, n + 1);
    if (buf == 0) {
        return 0;
    }
    j = 0;
    for (i = 0; i < len; i++) {
        switch (src[i]) {
        case '&':
            __builtin_memcpy(buf + j, str_amp_2, 5);
            j += 5;
            break;
        case '\'':
            __builtin_memcpy(buf + j, str_apos_2, 6);
            j += 6;
            break;
        case '"':
            __builtin_memcpy(buf + j, str_quot_2, 6);
            j += 6;
            break;
        case '<':
            __builtin_memcpy(buf + j, xml_escape_less_than_text, 4);
            j += 4;
            break;
        case '>':
            __builtin_memcpy(buf + j, xml_escape_greater_than_text, 4);
            j += 4;
            break;
        default:
            buf[j] = src[i];
            j++;
            break;
        }
    }
    buf[j] = 0;
    return buf;
}
