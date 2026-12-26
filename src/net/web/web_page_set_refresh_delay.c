/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

typedef struct WebPage WebPage;
struct WebPage {
    char _p0[0x5B0C];
    s32 refresh_delay;
};

s32 timer_start(s32);
s32 timer_reset(s32);
s32 timer_is_paused(s32);

/* Sets the page's refresh delay and restarts its timer if it is running. */
void web_page_set_refresh_delay(WebPage *page, s32 delay) {
    s32 timer;

    timer = (void *)((u8 *)page + 0x5AFC);
    page->refresh_delay = delay;
    if (timer_is_paused(timer) != 0) {
        timer_reset(timer);
        timer_start(timer);
    }
}
