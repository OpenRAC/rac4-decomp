/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

typedef struct WebPage {
    u8 pad0[0x5B18];
    s32 f5B18;
} WebPage;

s32 func_01F03D08(s32, WebPage *);

/* Returns 1 if the page has no object at 0x5B18, otherwise the result of running it on the page. */
s32 func_01EE7FDC(WebPage *page)
{
    if (page->f5B18 == 0) {
        return 1;
    }
    return func_01F03D08(page->f5B18, page);
}
