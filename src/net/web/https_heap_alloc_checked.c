/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 web_get_heap(void);
extern void *heap_alloc(s32, s32, s32, s32, void *);
extern void assert_fail(void *, s32);
extern char str_http_secure_cpp[];
/* Allocates `size` bytes from the web heap and reports an assertion when it fails. */
void *https_heap_alloc_checked(s32 size) {
    void *block = heap_alloc(web_get_heap(), size, 0, 0x69, str_http_secure_cpp);
    if (block == NULL) {
        assert_fail(str_http_secure_cpp, 0x6C);
    }
    return block;
}
