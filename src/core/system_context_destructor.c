/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 system_context_vtable[];
extern s32 func_0015DB88(void *);
/* Install the table and conditionally dispatch. */
void system_context_destructor(char *p, s32 flags)
{
    *(u8 **)(p + 0x10) = system_context_vtable;
    if (flags & 1) func_0015DB88(p);
}
