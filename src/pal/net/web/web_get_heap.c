/* cflags: -Os -G8 -mno-split-addresses -mips3 -mcpu=r4000 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct WebManager WebManager;
struct WebManager {
    char _p0[132];
    s32 heap;
};

s32 assert_fail(void *, s32);
extern WebManager *web_manager[];
extern s32 str_svbrowser_cpp[];

s32 web_get_heap(void) {
    if (web_manager[0] == NULL) {
        assert_fail(str_svbrowser_cpp, 109);
    }
    if (web_manager[0]->heap == 0) {
        assert_fail(str_svbrowser_cpp, 110);
    }
    return web_manager[0]->heap;
}
