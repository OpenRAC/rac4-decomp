/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(const char *, s32);
extern char str_csystem_context_base_cpp[];
/* Calls the handler with the fixed string and code, then returns one. */
s32 func_01EED500(void) {
    assert_fail(str_csystem_context_base_cpp, 0xF8);
    return 1;
}
