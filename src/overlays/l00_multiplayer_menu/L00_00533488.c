/* cflags: @ee296 -O2 -G0 */
#include "common.h"

s32 func_00408458(void *arg0, s32 (**arg1)(void *, s32), s32 arg2);
extern s32 func_L00_00533508(const char *, const char *);

/* Compares two strings (wrapper for func_L00_00533508) and returns its result. */
s32 func_L00_00533488(const char *a, const char *b) {
    return func_L00_00533508(a, b);
}
