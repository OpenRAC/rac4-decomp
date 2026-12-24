/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_003FE6F0(void *, s32, void *);

/* Calls func_003FE6F0 with the two arguments the other way round and no result pointer. */
s32 func_00408028(s32 method, void *object) {
    return func_003FE6F0(object, method, NULL);
}
