/* Not matching yet: BYTES 0/176; masked exact held for input-domain proof (tools/try_func.py func_01F04538 --diff). Not part of the build. */
/* The direct caller supplies an extent of 0x1000, which retail ignores. Both delimiter searches require terminated writable input and complete pairs. The caller does not establish those invariants before parsing; an added second-delimiter check costs four bytes. Keep this candidate outside src/. */
/* cflags: @ee296 -Os -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

extern char *func_00122160(char *searchee, char *lookfor);
#include "network_string.h"
extern char D_0019E068[];

s32 func_01F04538(NetworkStringTable *arg0, char *arg1, s32 extent)
{
    char *p = arg1;
    char *s1;
    char *cur;
    char *q;
    char *r;
    s32 i;

    if (func_00122160(p, D_0019E068) != 0) {
        i = 0;
        while (i < 0x40) {
            i++;
            cur = p;
            q = func_00122160(cur, D_0019E068);
            if (q == 0)
                break;
            s1 = q + 0xE;
            *q = 0;
            r = func_00122160(s1, D_0019E068);
            *r = 0;
            func_01F0435C(arg0, cur, s1);
            p = r + 0xE;
        }
    }
    return 1;
}
