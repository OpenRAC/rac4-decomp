/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 sv_socket_interface_vtable[];
extern void func_01EF5914(void);
/* Install the table and conditionally dispatch. */
void rtcomm_socket_interface_destructor(u8 **p, s32 flags)
{
    *p = sv_socket_interface_vtable;
    if (flags & 1) func_01EF5914();
}
