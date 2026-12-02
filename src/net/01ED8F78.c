/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"

typedef struct { u32 a; u32 b; } Pair;
s32 func_01ED8528(void *);
s32 func_01ED8BF0(void *, Pair);
extern s32 D_00199188[];

// Walks the set bits in arg0's mask at +0xC, calling the D_00199188 handler for each index and clearing its bit after func_01ED8BF0 accepts the result; returns 0 on success, -0x15 on a null arg0 or a rejected result.
s32 func_01ED8F78(s32 *arg0)
{
    Pair r;
    s32 var_s1;
    Pair (*fn)(s32, s32, s32);

    if (arg0 == NULL) {
fail:
        return -0x15;
    }
    var_s1 = func_01ED8528(arg0);
    if (var_s1 != 0xFFFF) {
        if (arg0[3] != 0) {
            fn = (Pair (*)(s32, s32, s32))D_00199188[0];
            do {
                r = fn(arg0[1], var_s1, 0);
                if (func_01ED8BF0(arg0, r) == 0) {
                    goto fail;
                }
                arg0[3] = (s32)(arg0[3] & ~(1 << var_s1));
                var_s1 = func_01ED8528(arg0);
                if (var_s1 == 0xFFFF) {
                    return 0;
                }
            } while (arg0[3] != 0);
        }
    }
    return 0;
}
