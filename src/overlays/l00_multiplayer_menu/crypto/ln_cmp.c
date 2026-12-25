#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_strcmp(s32, s32);

/* Compares the long names (+4) of two objects given as pointers to pointers. */
void ln_cmp(void **left, void **right) {
    libc_strcmp(*(s32 *)(*left + 4), *(s32 *)(*right + 4));
}
