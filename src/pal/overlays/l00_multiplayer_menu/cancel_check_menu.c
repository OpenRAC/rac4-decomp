/* cflags: -Wuninitialized */
#include "common.h"

/* Calls the callback with its argument, if there is a callback record, and returns whether it
   returned nonzero; 0 without one. */
s32 func_00413B10__pal(void *callback) {
    s32 (*result)(s32);
    s32 argument;
    void *record;

    record = callback;
    result = NULL;
    if (record != NULL) {
        result = *(s32 (**)(s32))record;
        argument = *(s32 *)((u8 *)record + 4);
        result = (s32 (*)(s32)) (result(argument) != 0);
    }
    return (s32) result;
}
