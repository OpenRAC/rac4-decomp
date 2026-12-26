/* cflags: -Os -G8 -mno-split-addresses -mips3 -mcpu=r4000 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebManager WebManager;
struct WebManager {
    char _p0[0x94];
    s32 alt_input;
};

s32 assert_fail(void *, s32);
extern WebManager *web_manager[];
extern s32 str_svbrowser_cpp[];

/* Returns the interface pointer at 0x94 of the web manager, asserting that it is set. */
s32 web_get_alt_input(void) {
    if (web_manager[0] == NULL) {
        assert_fail(str_svbrowser_cpp, 0x9D);
    }
    if (web_manager[0]->alt_input == 0) {
        assert_fail(str_svbrowser_cpp, 0x9E);
    }
    return web_manager[0]->alt_input;
}
