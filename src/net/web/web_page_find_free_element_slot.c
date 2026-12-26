/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(char *arg0, s32 arg1);
extern u8 str_cpage_cpp[];

/* Returns the index of the first free slot among the 256 elements of the page being built, or -1
   with an assertion when it is full. */
s32 web_page_find_free_element_slot(void *page) {
    s32 *element = (s32 *)(*(u32 *)((u8 *)page + 0x635C) + 8);
    s32 i;

    for (i = 0; i < 0x100; i++, element++) {
        if (*element == 0) {
            return i;
        }
    }
    assert_fail((char *)str_cpage_cpp, 0x5D5);
    return -1;
}
