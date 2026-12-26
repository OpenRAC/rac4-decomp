/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

s32 InitTLB();

/* Calls InitTLB (`InitTLB`). */
void kernel_reset_tlb(void) {
    InitTLB();
}
