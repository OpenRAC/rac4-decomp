/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(char *msg, s32 line);
extern s32 ui_widget_alloc(s32 size);
extern void text_tag_init(void *p, s32 a, s32 b);
extern char str_text_tag_module_cpp[];

/* Factory creation: allocates a 0x14C-byte widget, constructs it from the element and stores it
   through the third argument. */
void text_tag_module_create(s32 a0, s32 element, s32 a2, s32 parent, s32 context, s32 a5)
{
    s32 *out = (s32 *)a2;
    void *p;

    if (parent == 0) {
        assert_fail(str_text_tag_module_cpp, 0x1B);
    }
    p = (void *)ui_widget_alloc(0x14C);
    text_tag_init(p, element, context);
    *out = (s32)p;
}
