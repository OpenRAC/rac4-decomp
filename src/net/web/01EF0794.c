/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *web_copy_string(void *, const void *, s32);
extern s32 libc_strcmp(void *, const u8 *);
extern s32 func_01EF09DC();
extern s8 *func_0011A700(void *, s32);

/* Returns whether the given address equals the history's current entry, ignoring everything from
   the first '?' on. */
s32 func_01EF0794(s32 history, const void *url) {
    u8 url_copy[0x110];
    u8 current[0x101];
    s8 *query;

    web_copy_string(url_copy, url, 0x101);
    web_copy_string(current, (const void *)func_01EF09DC(history), 0x101);
    query = func_0011A700(url_copy, 0x3F);
    if (query != 0) {
        *query = 0;
    }
    query = func_0011A700(current, 0x3F);
    if (query != 0) {
        *query = 0;
    }
    return libc_strcmp(url_copy, current) == 0;
}
