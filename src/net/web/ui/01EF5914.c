/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 assert_fail(void *, s32);
extern s32 str_svsock_cpp_view[];
#define D_0019C8E0 (D_0019C8E0_[0])

/* Raises an assertion at line 0x34; probably a method that must be overridden. */
void func_01EF5914(void) {
    assert_fail(&str_svsock_cpp, 0x34);
}
