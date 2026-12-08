/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
/* PAL SCES_532.85 near draft.
 * SIZE ours 184 / disc 176.
 * This version checks the second delimiter before dereferencing and advances by 14 bytes only
 * after finding it. The closer versions left that read unguarded. Use writable terminated
 * input and verify the delimiter identity and registrar contract before landing.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01F04538__pal nonmatching/pal/net/func_01F04538.c --diff
 */
#include "common.h"

extern char *func_00122160(char *, char *);
extern void func_01F0435C__pal(s32, s32, s32);
extern char D_0019E068[];

/* Register up to 64 pairs from the delimited writable buffer. */
s32 func_01F04538__pal(s32 table, char *p)
{
    char *keyEnd;
    char *value;
    char *valueEnd;
    s32 i;

    if (func_00122160(p, D_0019E068) != NULL) {
        i = 0;
        while (i++ < 64) {
            keyEnd = func_00122160(p, D_0019E068);
            if (keyEnd == NULL)
                break;
            value = keyEnd + 14;
            *keyEnd = 0;
            valueEnd = func_00122160(value, D_0019E068);
            if (valueEnd == NULL)
                break;
            *valueEnd = 0;
            func_01F0435C__pal(table, (s32)p, (s32)value);
            p = valueEnd + 14;
        }
    }
    return 1;
}
