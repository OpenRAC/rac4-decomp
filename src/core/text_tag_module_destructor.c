/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern u8 D_0016FF28[];
extern s32 ui_tag_module_free(void *);
/* Install the table and conditionally dispatch. */
void text_tag_module_destructor(u8 **p, s32 flags)
{
    *p = D_0016FF28;
    if (flags & 1) ui_tag_module_free(p);
}
