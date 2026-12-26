/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void web_plugin_manager_init();
extern s32 web_plugin_manager_alloc(s32 arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern u8 *web_manager;
extern char str_svbrowser_cpp[];

// Allocate a 0x58-byte object, register it and store it in the global's field 0x30D0, asserting that it is not null.
void web_manager_create_plugin_manager(void) {
    u8 *base;
    u8 *p;
    s32 obj;
    base = web_manager;
    obj = web_plugin_manager_alloc(0x58);
    web_plugin_manager_init(obj);
    *(s32 *)(base + 0x30D0) = obj;
    p = web_manager;
    p = *(u8 **)(p + 0x30D0);
    if (p == 0) {
        assert_fail(str_svbrowser_cpp, 0x5DE);
    }
}
