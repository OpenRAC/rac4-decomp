/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses -fno-optimize-sibling-calls -Wa,-G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebManager {
    u8 pad0[0x8C];
    s32 host;
} WebManager;

void assert_fail(s32 *, s32);
extern WebManager *web_manager;
extern s32 str_svbrowser_cpp[];

/* Returns the interface pointer at 0x8C of the web manager, asserting that it is set. */
s32 web_get_host(void)
{
    WebManager *p;
    if (web_manager == NULL) {
        assert_fail(str_svbrowser_cpp, 0xB2);
    }
    p = web_manager;
    if (p->host == 0) {
        assert_fail(str_svbrowser_cpp, 0xB3);
    }
    p = web_manager;
    return p->host;
}
