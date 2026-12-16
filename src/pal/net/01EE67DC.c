/* cflags: @ee296 @eeas -Os -falign-jumps=1 -G0 -mno-split-addresses */
#include "common.h"
#include "network_string.h"
#include "network_diagnostic.h"

extern char D_0019B460[];
extern const char D_0019B538__pal[];
extern const char D_0019B540__pal[];
extern s32 func_0011AE00(const char *, const char *, u32);
extern char *func_00122110(char *, s32);

/* Resolve leading directory components against the current path. */
s32 func_01EE67DC__pal(void *context, char *path, char *relative)
{
    s32 parents;
    char *cursor;
    char *end;

    if (!*path || !relative)
        func_01F0C090(D_0019B460, 0x291);
    parents = 0;
    cursor = relative;
    for (;;) {
        if (func_0011AE00(D_0019B538__pal, cursor, 3) == 0) {
            cursor += 3;
            ++parents;
        } else if (func_0011AE00(D_0019B540__pal, cursor, 2) == 0) {
            cursor += 2;
        } else {
            break;
        }
    }
    if (parents > 0) {
        s32 remaining = parents;
        do {
            end = func_00122110(path, '/');
            if (end == NULL)
                func_01F0C090(D_0019B460, 0x2AB);
            *end = '-';
        } while (--remaining);
    }
    end = func_00122110(path, '/') + 1;
    func_01EEDCD0(end, cursor, 0x101 - (end - path));
    return 1;
}
