/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern void kernel_reset_tlb(void);
extern void exit_system_call(s32);
/* Prepare then pass through the argument. */
void exit_program(s32 a)
{
 kernel_reset_tlb(); exit_system_call(a);
}
