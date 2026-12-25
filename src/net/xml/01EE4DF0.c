/* cflags: @ee296 -Os -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern u32 libc_strlen(const char *);
extern void *xml_pool_alloc(s32 a0, u32 n);
extern char D_0019B010[];
extern char D_0019B018[];
extern char D_0019B020[];
extern char D_0019B028[];
extern char D_0019B030[];

/* Returns src with & ' " < > replaced by XML entities, in a buffer from heap (src itself if nothing changes). */
char *func_01EE4DF0(s32 heap, char *src, u32 len) {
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
            __builtin_memcpy(buf + j, D_0019B010, 5);
            j += 5;
            break;
        case '\'':
            __builtin_memcpy(buf + j, D_0019B018, 6);
            j += 6;
            break;
        case '"':
            __builtin_memcpy(buf + j, D_0019B020, 6);
            j += 6;
            break;
        case '<':
            __builtin_memcpy(buf + j, D_0019B028, 4);
            j += 4;
            break;
        case '>':
            __builtin_memcpy(buf + j, D_0019B030, 4);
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
