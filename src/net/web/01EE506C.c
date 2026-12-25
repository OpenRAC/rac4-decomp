/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern s32 web_get_heap(void);
extern void *func_01EF04A4(s32, s32, s32, s32, void *);
extern void assert_fail(void *, s32);
extern char D_0019B160[];
/* Allocates `size` bytes from the web heap and reports an assertion when it fails. */
void *func_01EE506C(s32 size) {
    void *block = func_01EF04A4(web_get_heap(), size, 0, 0x69, D_0019B160);
    if (block == NULL) {
        assert_fail(D_0019B160, 0x6C);
    }
    return block;
}
