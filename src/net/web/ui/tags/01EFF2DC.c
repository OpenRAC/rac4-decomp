/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char str_form_tag_cpp[];
extern void assert_fail(const char *, s32);
/* Set the state and report the location. */
s32 func_01EFF2DC(void *registry, void *item)
{
    char *p = registry;

    *(s32 *)(p + 0x2d8) = 1;
    assert_fail(str_form_tag_cpp, 0x1bd);
    return 0;
}
