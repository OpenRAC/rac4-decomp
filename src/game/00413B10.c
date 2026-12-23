/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct S {
    s32 fn;
    s32 arg;
} S;

/* Calls the cancel callback of a record with its argument and returns 1 when it reports a stop, 0
 * otherwise (and 0 for a null record). Parameter p is the record (callback, argument). */
s32 func_00413B10(S *p) {
    s32 r = 0;

    if (p) {
        r = p->fn;
        r = ((s32 (*)(s32))r)(p->arg) != 0;
    }
    return r;
}
