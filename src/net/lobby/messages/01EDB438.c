/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern u32 D_0016A078[];

/* Returns the id given, or for -1 the next value of a running sequence that skips 0. */
u32 func_01EDB438(u32 id) {
    if (id >= 0xFFFFFFFF) {
        if (D_0016A078[0] == 0xFFFFFFFF) {
            D_0016A078[0] = 0;
        }
        D_0016A078[0] = D_0016A078[0] + 1;
        return D_0016A078[0];
    }
    return id;
}
