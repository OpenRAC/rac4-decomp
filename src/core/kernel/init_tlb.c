/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 get_memory_size();
s32 init_tlb();
s32 init_tlb_32mb();

/* Sets up the TLB for the console's memory size: the 32 MB layout when memory is 0x02000000
   bytes, otherwise `init_tlb`. */
void InitTLB(void) {
    if (get_memory_size() == 0x02000000) {
        init_tlb_32mb();
        return;
    }
    init_tlb();
}
