/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

typedef struct WebPage WebPage;
struct WebPage {
    char _p0[0x5B0C];
    s32 f5B0C;
};

s32 func_01EF0BA8(s32);
s32 func_01EF0C54(s32);
s32 timer_is_paused(s32);

/* Sets the page's refresh delay and restarts its timer if it is running. */
void func_01EE94B4(WebPage *page, s32 delay) {
    s32 timer;

    timer = (void *)((u8 *)page + 0x5AFC);
    page->f5B0C = delay;
    if (timer_is_paused(timer) != 0) {
        func_01EF0C54(timer);
        func_01EF0BA8(timer);
    }
}
