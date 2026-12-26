/* cflags: -Os -G0 -mno-split-addresses -mips3 -mcpu=r4000 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebManager WebManager;
struct WebManager {
    char _p0[0x80];
    s32 input;
};

s32 assert_fail(void *, s32);
extern WebManager *web_manager;
extern s32 str_svbrowser_cpp[];

/* Returns the interface pointer at 0x80 of the web manager, asserting that it is set. */
s32 web_get_input(void) {
    if (web_manager == NULL) {
        assert_fail(str_svbrowser_cpp, 0x96);
    }
    if (web_manager->input == 0) {
        assert_fail(str_svbrowser_cpp, 0x97);
    }
    return web_manager->input;
}
