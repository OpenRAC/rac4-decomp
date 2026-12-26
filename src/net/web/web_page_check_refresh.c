/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct WebPage WebPage;
struct WebPage {
    char _p0[0x5B0C];
    s32 refresh_delay;
};

s32 timer_reset(s32);
s32 timer_elapsed_seconds(s32);
s32 timer_is_running(s32);

/* Returns 1 and restarts the page's timer when the refresh delay has passed. */
s32 web_page_check_refresh(WebPage *page) {
    s32 timer;

    timer = (void *)((u8 *)page + 0x5AFC);
    if ((timer_is_running(timer) != 0) && (timer_elapsed_seconds(timer) >= page->refresh_delay)) {
        timer_reset(timer);
        return 1;
    }
    return 0;
}
