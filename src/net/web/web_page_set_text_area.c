/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebPage WebPage;
struct WebPage {
    char _p0[0x5B1C];
    s32 text_area;
};

s32 assert_fail(void *, s32);
extern s32 str_cpage_cpp[];

/* Stores the object at 0x5B1C of the page, asserting that none is set. */
void web_page_set_text_area(WebPage *page, s32 object) {
    if (page->text_area != 0) {
        assert_fail(str_cpage_cpp, 0x731);
    }
    page->text_area = object;
}
