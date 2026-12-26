/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct WebPage {
    u8 pad0[0x5B18];
    s32 f5B18;
} WebPage;

s32 text_editable_tag_handle_input(s32, WebPage *);

/* Returns 1 if the page has no object at 0x5B18, otherwise the result of running it on the page. */
s32 web_page_update_text_input(WebPage *page)
{
    if (page->f5B18 == 0) {
        return 1;
    }
    return text_editable_tag_handle_input(page->f5B18, page);
}
