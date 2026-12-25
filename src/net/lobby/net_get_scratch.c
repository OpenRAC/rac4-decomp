/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
extern s32 D_0016A048[];
extern s32 D_0016A074[];
extern s32 (*D_00199180)(s32, void *, s32);

/* Allocates the 44-byte block on first use and returns it. */
s32 net_get_scratch(void) {
    s32 block = D_0016A074[0];
    if (block == 0) {
        block = D_00199180(0, D_0016A048, 0x2C);
        D_0016A074[0] = block;
    }
    return block;
}
