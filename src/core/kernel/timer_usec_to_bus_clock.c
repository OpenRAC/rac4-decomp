/* cflags: @ee29-01 -O2 -G0 */
#include "common.h"
#include "names/core.h"
/* Compiler-revision lead: RAC3 docs/us/compiler_matrix_i5bootn.md (GPL-3.0). */
extern u64 func_0012FEB0(u64,u64);
/* Form both unsigned products before dividing and combining. */
u64 timer_usec_to_bus_clock(u32 seconds,u32 microseconds)
{
    u64 second_ticks=(u64)seconds*0x08ca0000ULL;
    u64 scaled_usec=(u64)microseconds*0x08ca0000ULL;
    u64 usec_ticks=func_0012FEB0(scaled_usec,1000000ULL);
    return second_ticks+usec_ticks;
}
