/* cflags: -Os -G8 -mno-split-addresses -mips3 -mcpu=r4000 */
#include "network_allocator.h"
#include "network_diagnostic.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebManager WebManager;
struct WebManager {
    char _p0[0x84];
    s32 heap;
};

extern WebManager *web_manager[];
extern char str_svbrowser_cpp[];

/* Returns the web interface's heap, asserting that the manager and the heap exist. */
s32 web_get_heap(void) {
    if (web_manager[0] == NULL) {
        assert_fail(str_svbrowser_cpp, 0x6D);
    }
    if (web_manager[0]->heap == 0) {
        assert_fail(str_svbrowser_cpp, 0x6E);
    }
    return web_manager[0]->heap;
}
