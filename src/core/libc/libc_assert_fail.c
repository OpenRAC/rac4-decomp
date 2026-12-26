#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void libc_fiprintf(void *, char *, ...);
extern void libc_abort(void) __attribute__((noreturn));
extern u8 *libc_impure_ptr_view[];
extern char str_assertion_failed_file_line[];

/* Prints the failed expression, file and line to standard error and aborts. */
void libc_assert_fail(char *file, s32 line, char *expression) {
    libc_fiprintf(*(void **)(libc_impure_ptr_view[0] + 0xC), str_assertion_failed_file_line, expression, file, line);
    libc_abort();
}
