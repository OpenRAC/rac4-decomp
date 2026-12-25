/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

typedef struct WebPage {
    u8 pad0[0x5B1C];
    s32 f5B1C;
} WebPage;

s32 func_01F03D08(s32, WebPage *);

/* Returns 1 if the page has no object at 0x5B1C, otherwise the result of running it on the page. */
s32 func_01EE8010(WebPage *page)
{
    if (page->f5B1C == 0) {
        return 1;
    }
    return func_01F03D08(page->f5B1C, page);
}
