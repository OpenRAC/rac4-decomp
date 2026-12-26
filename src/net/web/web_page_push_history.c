/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 url_history_push(s32, s32);
s32 assert_fail(void *, s32);
extern s32 str_cpage_cpp[];

/* Pushes an address onto the page's history. Returns 1. */
s32 web_page_push_history(s32 page, s32 url) {
    if (url == 0) {
        assert_fail(str_cpage_cpp, 0x30D);
    }
    url_history_push(page + 0x3AD8, url);
    return 1;
}
