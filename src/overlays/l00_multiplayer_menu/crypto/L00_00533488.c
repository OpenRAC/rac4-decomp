/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

s32 alg_call_init_if_unset(void *arg0, s32 (**arg1)(void *, s32), s32 arg2);
extern s32 dnas_strcmp(const char *, const char *);

/* Compares two strings (wrapper for `dnas_strcmp`) and returns its result. */
s32 func_L00_00533488(const char *a, const char *b) {
    return dnas_strcmp(a, b);
}
