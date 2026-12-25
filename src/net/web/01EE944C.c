/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct WebPage WebPage;
struct WebPage {
    char _p0[0x5B0C];
    s32 f5B0C;
};

s32 func_01EF0C54(s32);
s32 func_01EF0C84(s32);
s32 timer_is_running(s32);

/* Returns 1 and restarts the page's timer when the refresh delay has passed. */
s32 func_01EE944C(WebPage *page) {
    s32 timer;

    timer = (void *)((u8 *)page + 0x5AFC);
    if ((timer_is_running(timer) != 0) && (func_01EF0C84(timer) >= page->f5B0C)) {
        func_01EF0C54(timer);
        return 1;
    }
    return 0;
}
