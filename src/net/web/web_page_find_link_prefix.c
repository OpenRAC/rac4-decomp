/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char *libc_strstr(char *searchee, char *lookfor);
extern void web_set_error(s32 arg0);
extern void *urischeme_mgr_get_instance();
extern s32 urischeme_mgr_has_handler();
extern void assert_fail(const char *, s32);
extern u8 str_cpage_cpp[];
extern char web_url_prefix_marker[];

/* Looks for a marker in an address and, when found, checks whether the current page has an
   element named by the text before it (15 bytes at most); sets error 0x20 if not. Returns that
   element, or 0. */
s32 web_page_find_link_prefix(s32 page, char *url) {
    typedef struct { char b[15]; } Rec;
    Rec buf;
    char *marker;
    s32 prefix_length;
    s32 element;

    element = 0;
    marker = libc_strstr(url, web_url_prefix_marker);
    if (marker != 0) {
        prefix_length = marker - url;
        if (prefix_length >= 0xF) {
            assert_fail(str_cpage_cpp, 0x74D);
        }
        buf = *(Rec *)url;
        buf.b[prefix_length] = 0;
        element = urischeme_mgr_has_handler(urischeme_mgr_get_instance(), &buf);
        if (element == 0) {
            web_set_error(0x20);
        }
    }
    return element;
}
