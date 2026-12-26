/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 web_get_heap(void);
extern void *heap_alloc(s32, s32, s32, s32, void *);
extern void assert_fail(void *, s32);
extern char str_login_tag_module_cpp[];
/* Allocates a block of the given size from the heap, asserting on failure, and returns it. */
void *login_tag_module_alloc(s32 size) {
    void *p = heap_alloc(web_get_heap(), size, 0, 0xCA, str_login_tag_module_cpp);
    if (p == NULL) {
        assert_fail(str_login_tag_module_cpp, 0xCD);
    }
    return p;
}
