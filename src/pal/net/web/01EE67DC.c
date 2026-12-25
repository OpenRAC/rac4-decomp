/* cflags: @ee296 @eeas -Os -falign-jumps=1 -G0 -mno-split-addresses */
#include "common.h"
#include "network_string.h"
#include "network_diagnostic.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

extern char D_0019B460[];
extern const char D_0019B538__pal[];
extern const char D_0019B540__pal[];
extern s32 libc_strncmp(const char *, const char *, u32);
extern char *libc_strrchr(char *, s32);

/* Resolve leading directory components against the current path. */
s32 func_01EE67DC__pal(void *context, char *path, char *relative)
{
    s32 parents;
    char *cursor;
    char *end;

    if (!*path || !relative)
        assert_fail(D_0019B460, 0x291);
    parents = 0;
    cursor = relative;
    for (;;) {
        if (libc_strncmp(D_0019B538__pal, cursor, 3) == 0) {
            cursor += 3;
            ++parents;
        } else if (libc_strncmp(D_0019B540__pal, cursor, 2) == 0) {
            cursor += 2;
        } else {
            break;
        }
    }
    if (parents > 0) {
        s32 remaining = parents;
        do {
            end = libc_strrchr(path, '/');
            if (end == NULL)
                assert_fail(D_0019B460, 0x2AB);
            *end = '-';
        } while (--remaining);
    }
    end = libc_strrchr(path, '/') + 1;
    web_copy_string(end, cursor, 0x101 - (end - path));
    return 1;
}
