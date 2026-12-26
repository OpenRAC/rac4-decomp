/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

s32 exit_program();

/* Calls `exit_program`, probably the system exit call. */
void libc_glue_exit(void) {
    exit_program();
}
