#include "common.h"

// Call func_L00_0076C7B0 for arg1 and for arg1 + 0xC.

extern void func_L00_0076C7B0(s32 arg0, u8 *arg1);

/* Recycles the entries of both queues of a double-buffered list into its pool. */
void func_L00_0076C820(s32 pool, u8 *queues) {
    func_L00_0076C7B0(pool, queues);
    func_L00_0076C7B0(pool, queues + 0xC);
}
