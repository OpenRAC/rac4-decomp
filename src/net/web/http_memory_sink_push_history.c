/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

extern s32 web_get_manager(void);
extern void web_page_push_history(void *, s32);

// Passes the first non-empty child of the object returned by `web_get_manager` (offsets 0xA8, then 0xA4) to `web_page_push_history`.
void http_memory_sink_push_history(void *arg0, void *arg1, s32 arg2) {
    u8 *manager;
    u8 *child;
    s32 value;

    manager = (u8 *)web_get_manager();
    value = arg2;
    child = *(u8 **)(manager + 0xA8);
    if (child == NULL || *(s32 *)(child + 0x3A30) == 0) {
        child = *(u8 **)(manager + 0xA4);
        arg2 = 0;
        if (child == NULL || *(s32 *)(child + 0x3A30) == 0) {
            child = NULL;
        }
    }
    if (child != NULL) {
        web_page_push_history(child, value);
    }
}
