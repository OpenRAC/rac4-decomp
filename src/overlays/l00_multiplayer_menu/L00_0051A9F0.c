/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern void func_L00_004FAD28(void *);

/* Gives a block back with func_L00_004FAD28, unless the pointer is null. */
void func_L00_0051A9F0(void *block) {
    if (block != 0) {
        func_L00_004FAD28(block);
    }
}
