#include "common.h"
#include "names/core.h"

extern void libc_glue_exit(s32) __attribute__((noreturn));

/* Ends the program with status 1; does not return. */
void libc_abort(void) {
    libc_glue_exit(1);
}
