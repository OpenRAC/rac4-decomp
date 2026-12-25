/* cflags: @ee296 -Os -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"

extern char *libc_strstr(const char *, const char *);
extern s32 func_01F0435C(s32, char *, char *);
extern const char D_0019E068[];

/* Cuts the text at its 14-character marks into pairs, at most 64 of them, and hands each pair on. */
s32 func_01F04538(s32 arg0, char *text) {
    s32 count;
    char *mark;
    char *value;
    char *end;

    if (libc_strstr(text, D_0019E068) != 0) {
        for (count = 0; count < 0x40; count++) {
            mark = libc_strstr(text, D_0019E068);
            if (mark == 0) {
                break;
            }
            value = mark + 14;
            *mark = 0;
            end = libc_strstr(value, D_0019E068);
            *end = 0;
            func_01F0435C(arg0, text, value);
            text = end + 14;
        }
    }
    return 1;
}
