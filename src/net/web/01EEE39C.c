/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebManager WebManager;
struct WebManager {
    char _p0[0x88];
    s32 sound;
};

s32 assert_fail(void *, s32);
extern WebManager *web_manager;
extern s32 str_svbrowser_cpp[];

/* Returns the interface pointer at 0x88 of the web manager, asserting that it is set. */
s32 func_01EEE39C(void) {
    WebManager *p;
    p = web_manager;
    if (p == NULL) {
        assert_fail(str_svbrowser_cpp, 0xA4);
    }
    p = web_manager;
    if (p->sound == 0) {
        assert_fail(str_svbrowser_cpp, 0xA5);
    }
    p = web_manager;
    return p->sound;
}
