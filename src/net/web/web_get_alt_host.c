/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebManager WebManager;
struct WebManager {
    char _p0[0xA0];
    s32 alt_host;
};

void assert_fail(void *, s32);
extern WebManager *web_manager;
extern s32 str_svbrowser_cpp[];

/* Returns the interface pointer at 0xA0 of the web manager, asserting that it is set. */
s32 web_get_alt_host(void) {
    WebManager *p;
    if (web_manager == NULL) {
        assert_fail(str_svbrowser_cpp, 0xB9);
    }
    p = web_manager;
    if (p->alt_host == 0) {
        assert_fail(str_svbrowser_cpp, 0xBA);
    }
    p = web_manager;
    return p->alt_host;
}
