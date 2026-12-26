/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebManager WebManager;
struct WebManager {
    char _p0[0x24];
    s32 f24;
    char _p28[0x50];
    s32 renderer;
    s32 f7C;
};

void assert_fail(void *, s32);
extern WebManager *web_manager;
extern s32 str_svbrowser_cpp[];

/* Returns the interface pointer at 0x7C or 0x78 (chosen by the field at 0x24) of the web
   manager, asserting that it is set. */
s32 web_get_renderer(void) {
    s32 ret = 0;
    if (web_manager != NULL) {
        if (web_manager->f24 != 0) {
            if (web_manager->f7C == 0) {
                assert_fail(str_svbrowser_cpp, 0x83);
            }
            ret = web_manager->f7C;
        } else {
            if (web_manager->renderer == 0) {
                assert_fail(str_svbrowser_cpp, 0x88);
            }
            ret = web_manager->renderer;
        }
    }
    return ret;
}
