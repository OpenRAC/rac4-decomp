#include "common.h"
#include "names/core.h"

extern u64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64 arg0, s64 arg1);

// Fetch the current handle and pass it with 0x24000 to func_0012FEB0.
void func_L00_0077E000(void) {
    func_0012FEB0(timer_get_ticks(), 0x24000);
}
