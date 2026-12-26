/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(void *, s32);
extern s32 web_get_heap(void);
extern void heap_free(s32, s32);
extern char str_svtag_cpp[];
/* Base widget cleanup: frees the widget's context block. */
void ui_widget_cleanup(u8 *widget) {
    if (*(s32 *)(widget + 0x80) == 0) {
        assert_fail(str_svtag_cpp, 0xE7);
    }
    heap_free(web_get_heap(), *(s32 *)(widget + 0x80));
}
