/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern s32 web_get_heap(void);
extern void *func_01EF04A4(s32, s32, s32, s32, void *);
extern void assert_fail(void *, s32);
extern char D_0019E3C8[];
/* Allocates a block of the given size from the heap, asserting on failure, and returns it. */
void *func_01F07C80(s32 size) {
    void *p = func_01EF04A4(web_get_heap(), size, 0, 0xCA, D_0019E3C8);
    if (p == NULL) {
        assert_fail(D_0019E3C8, 0xCD);
    }
    return p;
}
