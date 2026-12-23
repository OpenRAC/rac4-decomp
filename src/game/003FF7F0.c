/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_003FF868(void *arg0);
s32 func_00408458(void *arg0, s32 (**arg1)(void *, s32), s32 arg2);

/* Validates the crypto object a0, calls the getter get with a local pointer (0x205 when it
 * returns 0) and passes that pointer and a2 to func_00408458. Returns the first error code,
 * otherwise func_00408458's result. */
s32 func_003FF7F0(void *obj, s32 (*get)(void *), s32 arg)
{
    void *value;
    s32 err;

    err = func_003FF868(obj);
    if (err != 0) {
        return err;
    }
    if (get(&value) == 0) {
        return 0x205;
    }
    return func_00408458(obj, value, arg);
}
