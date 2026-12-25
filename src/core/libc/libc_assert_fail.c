#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void func_0011C750(void *, char *, ...);
extern void func_0011EA90(void) __attribute__((noreturn));
extern u8 *libc_impure_ptr_view[];
extern char D_001925E0[];

/* Prints the failed expression, file and line to standard error and aborts. */
void libc_assert_fail(char *file, s32 line, char *expression) {
    func_0011C750(*(void **)(libc_impure_ptr_view[0] + 0xC), D_001925E0, expression, file, line);
    func_0011EA90();
}
