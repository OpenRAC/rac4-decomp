/* cflags: -Os -G0 -mno-split-addresses -mips3 -mcpu=r4000 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebManager WebManager;
struct WebManager {
    char _p0[0x9C];
    s32 alt_sound;
};

s32 assert_fail(void *, s32);
extern WebManager *web_manager;
extern s32 str_svbrowser_cpp[];

/* Returns the interface pointer at 0x9C of the web manager, asserting that it is set. */
s32 web_get_alt_sound(void) {
    if (web_manager == NULL) {
        assert_fail(str_svbrowser_cpp, 0xAB);
    }
    if (web_manager->alt_sound == 0) {
        assert_fail(str_svbrowser_cpp, 0xAC);
    }
    return web_manager->alt_sound;
}
