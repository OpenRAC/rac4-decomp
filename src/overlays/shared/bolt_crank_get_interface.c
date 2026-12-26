#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void func_L01_00481780(void);
extern void moby_claim_target(void);
void *bolt_crank_interface[2] = {(void *)func_L01_00481780, (void *)moby_claim_target};

/* For selector 5, writes 16 to the output and returns the address of the two-function table
   `bolt_crank_interface`; otherwise returns 0. */
s32 bolt_crank_get_interface(s32 unused, s32 selector, u32 *size_out) {
    if (selector == 5) {
        *size_out = 16;
        return (u32)bolt_crank_interface;
    }
    return 0;
}
