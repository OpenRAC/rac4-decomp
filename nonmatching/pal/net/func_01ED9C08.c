/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near draft.
 * SIZE ours 76 / disc 88.
 * Grouping the subtype-tested kinds recovers the supported kind and subtype rules while
 * leaving fewer instructions than retail. Retail's separate threshold branches and return
 * blocks remain the useful structural distinction.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01ED9C08__pal nonmatching/pal/net/func_01ED9C08.c --diff
 */
#include "common.h"

/* Checks the request kind and its subtype. */
s32 func_01ED9C08__pal(u32 kind, u32 subtype)
{
    switch (kind) {
    case 3:
        goto valid;
    case 4:
        goto limited;
    case 5:
        goto limited;
    case 6:
        goto valid;
    }
    return 0;

limited:
    if (subtype < 2)
        return 0;
valid:
    return 1;
}
