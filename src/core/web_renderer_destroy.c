/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 web_renderer_vtable[];
extern s32 func_0015DB88(void *);
/* Install the table and conditionally dispatch. */
void web_renderer_destroy(u8 **p, s32 flags)
{
    *p = web_renderer_vtable;
    if (flags & 1) func_0015DB88(p);
}
