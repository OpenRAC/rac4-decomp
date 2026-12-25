/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"

s32 func_00127000();
s32 func_00127010();
s32 func_0012D098();

/* Sets up the TLB for the console's memory size: the 32 MB layout when memory is 0x02000000
   bytes, otherwise func_00127010. */
void InitTLB(void) {
    if (func_00127000() == 0x02000000) {
        func_0012D098();
        return;
    }
    func_00127010();
}
