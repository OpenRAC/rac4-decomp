/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 assert_fail(void *, s32);
extern s32 str_csystem_context_base_cpp_view[];
#define D_0019C2D8 (D_0019C2D8_[0])

/* Raises an assertion. */
void func_01EED4B4(void) {
    assert_fail(&str_csystem_context_base_cpp, 0xE0);
}
