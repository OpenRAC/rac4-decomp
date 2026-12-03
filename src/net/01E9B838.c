/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad0[0x30];
    s32 f30;
} Type1;
extern void func_0011A370(u8 *, u8 *, s32);

// Copies arg4 bytes from arg3 into the buffer at arg1 (after arg2 words) when they fit in arg0's room; -0x21F if not.
s32 func_01E9B838(Type1 *arg0, s32 arg1, s32 arg2, u8 *arg3, s32 arg4) {
    s32 room = arg0->f30 - arg2 * 4;

    if (arg3 == 0) {
        return 0;
    }
    if (arg4 < 0 || room < arg4) {
        return -0x21F;
    }
    func_0011A370((u8 *)(arg2 * 4 + arg1), arg3, arg4);
    return 0;
}
