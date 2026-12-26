/* cflags: -Os -G8 -mno-split-addresses -mips3 -mcpu=r4000 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebManager WebManager;
struct WebManager {
    char _p0[0x98];
    s32 alt_heap;
};

s32 assert_fail(void *, s32);
extern WebManager *web_manager[];
extern s32 str_svbrowser_cpp[];

/* Returns the interface pointer at 0x98 of the web manager, asserting that it is set. */
s32 web_get_alt_heap(void) {
    if (web_manager[0] == NULL) {
        assert_fail(str_svbrowser_cpp, 0x74);
    }
    if (web_manager[0]->alt_heap == 0) {
        assert_fail(str_svbrowser_cpp, 0x75);
    }
    return web_manager[0]->alt_heap;
}
