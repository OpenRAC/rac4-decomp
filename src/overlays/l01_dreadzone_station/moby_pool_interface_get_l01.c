/* cflags: @ee29 -O2 -G0 -Wuninitialized -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 selector15_interface[];

/* For selector 15, stores 16 in the size output and returns the table at `selector15_interface`, probably a
   class interface; otherwise returns 0. */
int moby_pool_interface_get_l01(int a1, int selector, u32 *size_out) {
    if (selector != 15)
        return 0;
    *size_out = 16;
    return (u32)selector15_interface;
}
