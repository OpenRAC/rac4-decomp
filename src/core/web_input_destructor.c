/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 web_input_vtable[];
extern s32 func_0015DB88(void *);
/* Install the table and conditionally dispatch. */
void web_input_destructor(char *p, s32 flags)
{
    *(u8 **)(p + 0xd8) = web_input_vtable;
    if (flags & 1) func_0015DB88(p);
}
