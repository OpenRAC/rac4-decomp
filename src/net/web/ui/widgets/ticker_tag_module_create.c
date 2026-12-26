/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(char *msg, s32 line);
extern s32 ui_widget_alloc(s32 size);
extern void ticker_tag_construct(void *p, s32 a, s32 b);
extern char str_ticker_tag_module_cpp[];

/* Allocate the 0xC8 record, seed it from the two arguments and hand it back
   through OUT; a zero FLAG raises the 0x1B message first. */
void ticker_tag_module_create(s32 a0, s32 node, s32 a2, s32 a3, s32 a4, s32 a5)
{
    s32 *out_widget = (s32 *)a2;
    void *widget;

    if (a3 == 0) {
        assert_fail(str_ticker_tag_module_cpp, 0x1B);
    }
    widget = (void *)ui_widget_alloc(0xC8);
    ticker_tag_construct(widget, node, a4);
    *out_widget = (s32)widget;
}
